#include <my_libraries/ApiHandler.h>
const std::string cookieFile = "cookies.txt";

ApiHandler::ApiHandler()
{
    cookie_setup();
}

vector<OmmRecord> ApiHandler::get_omm_data_queue()
{
    vector<OmmRecord> returnVec;
    while(!dataQueue.empty())
    {
        OmmRecord data = dataQueue.pop();
        returnVec.push_back(data);
    }
    return returnVec;
}

vector<noradRequest> ApiHandler::get_error_queue()
{
    vector<noradRequest> returnVec;
    while(!errorQueue.empty())
    {
        noradRequest error = errorQueue.pop();
        returnVec.push_back(error);
    }
    return returnVec;
}

void ApiHandler::norad_omm_request(const std::string &noradID)
{
    thread t1(&ApiHandler::get_omm_from_request, this, noradID);
    t1.detach();
}

void ApiHandler::get_omm_from_request(const std::string &noradID)
{
    // The gp class returns the newest element set as OMM keywords
    // (MEAN_MOTION, ECCENTRICITY, ...). Read those, not the TLE_LINE fields,
    // which can't hold catalog numbers above 99999.
    const std::string requestUrl = "https://www.space-track.org/basicspacedata/query/class/gp/NORAD_CAT_ID/" + noradID + "/format/json/";
    try
    {
        json response = request(requestUrl);
        if(!response.is_array() || response.empty())
        {
            throw std::runtime_error("no element set returned for NORAD ID " + noradID);
        }
        OmmRecord omm = response[0].get<OmmRecord>();
        dataQueue.push(omm);
    }
    catch(const std::exception& e)
    {
        std::cerr << "Satellite request for " << noradID << " failed: " << e.what() << "\n";
        errorQueue.push({noradID, false});
    }
    catch(...)
    {
        errorQueue.push({noradID, false});
    }
}


json ApiHandler::request(const std::string &url)
{
    std::ostringstream responseStream;
    try
    {
        //cleanup 
        curlpp::Cleanup cleanup;
        // Our request to be sent.
        curlpp::Easy request;
        //set stream for data to be written to
        request.setOpt(curlpp::options::WriteStream(&responseStream));
        // Set the URL.
        request.setOpt<curlpp::options::Url>(url);
        request.setOpt<curlpp::options::CookieFile>("cookies.txt");
        request.perform();

        return json::parse(responseStream.str());
    }
    catch(curlpp::RuntimeError & e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(curlpp::LogicError & e)
    {
        std::cout << e.what() << std::endl;
    }
    return json(nullptr);
}


void ApiHandler::cookie_setup()
{
    if(is_session_active())
    {
        return;
    }
    const std::map<std::string, std::string> dotenv = load_dotenv(".env");

    const std::string loginUrl = "https://www.space-track.org/ajaxauth/login";
    const std::string username = get_credential(dotenv, "SPACETRACK_USERNAME", "USERNAME");
    const std::string password = get_credential(dotenv, "SPACETRACK_PASSWORD", "PASSWORD");

    if (username.empty() || password.empty())
    {
        std::cerr << "Space-Track credentials not found. Create a .env file in the folder the app "
                     "is run from containing SPACETRACK_USERNAME=... and SPACETRACK_PASSWORD=... "
                     "(see .env.example). Satellite lookups will fail until then." << std::endl;
        return;
    }

    const std::string postFields = "identity=" + username + "&password=" + password;
    try
    {
        curlpp::Cleanup cleanup;

        // Our request to be sent.
        curlpp::Easy request;
        // Set the URL.
        request.setOpt<curlpp::options::Url>(loginUrl);
        request.setOpt<curlpp::options::PostFields>(postFields);
        request.setOpt<curlpp::options::PostFieldSize>(postFields.length());

        // Save the session cookie to a file
        request.setOpt<curlpp::options::CookieFile>(""); // Needed to enable cookie engine
        request.setOpt<curlpp::options::CookieJar>("cookies.txt");

        // Send request and get a result.
        // By default the result goes to standard output.
        request.perform();

        std::cout << "Login completed and cookies saved to cookies.txt" << std::endl;
    }
    catch(curlpp::RuntimeError & e)
    {
        std::cout << e.what() << std::endl;
    }
    catch(curlpp::LogicError & e)
    {
        std::cout << e.what() << std::endl;
    }
}

bool ApiHandler::is_session_active()
{
    std::ifstream file(cookieFile);
    if (!file.is_open())
    {
        std::cerr << "Could not open " << cookieFile << ". Assuming no active session." << std::endl;
        return false;
    }

    std::string line;
    time_t currentTime = std::time(nullptr);

    while (std::getline(file, line))
    {
        if (line.empty() || (line[0] == '#' && line[1] == ' '))
            continue; // Skip comments and empty lines

        std::istringstream iss(line);
        std::string domain, includeSubdomains, path, secure, expiryStr, name, value;

        iss >> domain >> includeSubdomains >> path >> secure >> expiryStr >> name >> value;

        if (name == "chocolatechip")
        {
            long expiry = std::stol(expiryStr);

            if (expiry == 0)
            {
                std::cout << "chocolatechip cookie is a session cookie with no expiry. Assuming active session." << std::endl;
                return true; // Session cookie (valid until browser/session close)
            }

            if (expiry > currentTime)
            {
                std::cout << "Found valid chocolatechip cookie. Session is active." << std::endl;
                return true; // Active session found
            }
            else
            {
                std::cout << "chocolatechip cookie expired." << std::endl;
                return false; // Expired session
            }
        }
    }

    std::cout << "No chocolatechip cookie found in " << cookieFile << std::endl;
    return false; // No chocolatechip cookie found
}

// Trims whitespace from both ends. This also removes the '\r' left at the end
// of each line when the .env file has Windows (CRLF) line endings.
static std::string trim(const std::string &s)
{
    const char *ws = " \t\r\n";
    const size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    const size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

// Reads KEY=VALUE lines into a map. Values are NOT put into the process
// environment: that needed setenv (POSIX only), and on Windows it would mix
// with built-in variables such as USERNAME.
std::map<std::string, std::string> ApiHandler::load_dotenv(const std::string &fileName)
{
    std::map<std::string, std::string> values;
    std::ifstream envFile(fileName);
    if (!envFile.is_open()) {
        std::cerr << "Could not open " << fileName << std::endl;
        return values;
    }

    std::string line;
    while (std::getline(envFile, line)) {
        line = trim(line);
        // Ignore comments and empty lines
        if (line.empty() || line[0] == '#') continue;

        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = trim(line.substr(0, eq));
        std::string value = trim(line.substr(eq + 1));

        // Allow optional surrounding quotes: KEY="value" or KEY='value'
        if (value.size() >= 2 && (value.front() == '"' || value.front() == '\'') && value.back() == value.front())
            value = value.substr(1, value.size() - 2);

        if (!key.empty()) values[key] = value;
    }
    return values;
}

// Looks up a credential: first `key` in .env, then the older `legacyKey` in .env
// (the original macOS .env used USERNAME/PASSWORD), then `key` as a real
// environment variable. The legacy names are never read from the environment,
// because Windows always sets USERNAME to the Windows login name.
std::string ApiHandler::get_credential(const std::map<std::string, std::string> &dotenv,
                                       const std::string &key, const std::string &legacyKey)
{
    auto it = dotenv.find(key);
    if (it != dotenv.end() && !it->second.empty()) return it->second;

    it = dotenv.find(legacyKey);
    if (it != dotenv.end() && !it->second.empty()) return it->second;

    if (const char *fromEnv = std::getenv(key.c_str())) return fromEnv;
    return "";
}