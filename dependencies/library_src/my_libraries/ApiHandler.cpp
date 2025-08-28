#include <my_libraries/ApiHandler.h>
const std::string cookieFile = "cookies.txt";

ApiHandler::ApiHandler()
{
    cookie_setup();
}

vector<Tle> ApiHandler::get_tle_data_queue()
{
    vector<Tle> returnVec;
    while(!dataQueue.empty())
    {
        Tle data = dataQueue.pop();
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

void ApiHandler::norad_tle_request(const std::string &noradID)
{
    thread t1(&ApiHandler::get_tle_from_request, this, noradID);
    t1.detach();
}

void ApiHandler::get_tle_from_request(const std::string &noradID)
{
    const std::string requestUrl = "https://www.space-track.org/basicspacedata/query/class/gp/NORAD_CAT_ID/" + noradID + "/";
    try
    {
        json response = request(requestUrl);
        Tle tle(response[0]["TLE_LINE0"],response[0]["TLE_LINE1"],response[0]["TLE_LINE2"]);
        dataQueue.push(tle);        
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
    load_dotenv(".env");

    const std::string loginUrl = "https://www.space-track.org/ajaxauth/login";
    const std::string username = std::getenv("USERNAME");
    const std::string password = std::getenv("PASSWORD");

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

void ApiHandler::load_dotenv(const std::string &fileName)
{
    std::ifstream envFile(fileName);
    if (!envFile.is_open()) {
        std::cerr << "Could not open " << fileName << std::endl;
        return;
    }

    std::string line;
    while (std::getline(envFile, line)) {
        // Ignore comments and empty lines
        if (line.empty() || line[0] == '#') continue;

        std::istringstream lineStream(line);
        std::string key, value;

        if (std::getline(lineStream, key, '=') && std::getline(lineStream, value)) {
            // Trim whitespace (optional, can add more robust trimming if needed)
            while (!key.empty() && isspace(key.back())) key.pop_back();
            while (!value.empty() && isspace(value.front())) value.erase(value.begin());

            setenv(key.c_str(), value.c_str(), 1);  // POSIX: Linux/macOS
        }
    }
}