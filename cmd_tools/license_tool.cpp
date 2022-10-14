#include <iostream>
#include <cxxopts.hpp>
#include "license.h"

int main(int argc, char* argv[]) {
    cxxopts::Options options("jvl_license_tool", "create jvl soft license");

    options.add_options()
        ("k,key", "Private Key", cxxopts::value<std::string>())
        ("d,date", "Date limit for license", cxxopts::value<std::string>())
        ("m,modules", "License modules", cxxopts::value<std::string>()->default_value("fbcmit"))
        ("f,fingerprint", "Fingerprint", cxxopts::value<std::string>())
        ("o,output", "Output license path", cxxopts::value<std::string>())
        ("h,help", "Print usage")
    ;

    auto result = options.parse(argc, argv);

    if (result.count("help") || !result.count("key") ||
            !result.count("date") || !result.count("fingerprint") || !result.count("output"))
    {
      std::cout << options.help() << std::endl;
      exit(0);
    }

    std::string key = result["key"].as<std::string>();
    std::string date = result["date"].as<std::string>();
    std::string modules = result["modules"].as<std::string>();
    std::string fingerprint = result["fingerprint"].as<std::string>();
    std::string output = result["output"].as<std::string>();

    create_soft_license(key.c_str(), date.c_str(), modules.c_str(), fingerprint.c_str(), output.c_str());
    return 0;
}

