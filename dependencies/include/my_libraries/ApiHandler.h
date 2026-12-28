#pragma once

//-------curl libraries
#include <curlpp/cURLpp.hpp>
#include <curlpp/Easy.hpp>
#include <curlpp/Options.hpp>
#include <curlpp/Exception.hpp>
//-------json library
#include <nlohmann/json.hpp>

#include <my_libraries/TSqueue.h>
#include <my_libraries/omm.h>

#include <libsgp4/SGP4.h>
#include <libsgp4/Tle.h>
#include <libsgp4/DateTime.h>
#include <libsgp4/CoordTopocentric.h>
#include <libsgp4/CoordGeodetic.h>
#include <libsgp4/Observer.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <map>
#include <string>

using namespace std;
using namespace libsgp4;
using namespace curlpp::options;
using json = nlohmann::json;


//ApiHandler made to work with opengl
//request are made and then retrieve through thread safe queues

struct noradRequest
{
    string noradID;
    bool requestStatus;
};

class ApiHandler
{
public:
    ApiHandler();
    vector<OmmRecord> get_omm_data_queue();
    vector<noradRequest> get_error_queue();

    void norad_omm_request(const std::string &noradID);

private:
    TSqueue<OmmRecord> dataQueue;
    TSqueue<noradRequest> errorQueue;
    void cookie_setup();
    static bool is_session_active();
    static std::map<std::string, std::string> load_dotenv(const std::string &fileName);
    static std::string get_credential(const std::map<std::string, std::string> &dotenv,
                                      const std::string &key, const std::string &legacyKey);
    json request(const std::string &url);
    void get_omm_from_request(const std::string &noradID);
};