#include "LogAnalyzer.h"

#include <fstream>
#include <iostream>
#include <string_view>
#include <vector>
#include <algorithm>
//#include <filesystem>

bool LogAnalyzer::Analyze(const std::string& fpath) 
{
    result.clear();
    result = {{"[INFO]", 0}, {"[WARNING]", 0}, {"[ERROR]", 0}, {"else", 0}};
    error_messages.clear();
    std::ifstream istrm(fpath);
    if (!istrm.is_open()) {
        std::cerr << "failed to open " << fpath << '\n';
        return false;
    }
    else {
        std::string str;
        while (std::getline(istrm, str))
        {
            std::string_view str_vw{};
            if (str.find("[INFO]") != std::string::npos)
                result["[INFO]"] ++;
            else if (str.find("[WARNING]")!= std::string::npos)
                result["[WARNING]"] ++;
            else if (str.find("[ERROR]")!= std::string::npos) {
                result["[ERROR]"] ++;
                str_vw = str;
                auto ptr = str.find("]");
                if (ptr != std::string::npos && ptr + 2 < str.length()) {
                    std::string_view str_vw_sub = str_vw.substr(ptr + 2);
                    //std::cout << "string is: " << str_vw_sub << '\n';
                    error_messages[std::string(str_vw_sub)] ++;
                } else 
                    std::cerr << "String is wrong " << str << '\n';
            }
            else 
                result["else"]++;
        }
    }
return true;
}

void LogAnalyzer::PrintResult() const 
{
    for (const auto& [line, count] : result)
        std::cout << count << " occorance(s) of line " << line << '\n';
    std::cout << " done " << '\n';

    std::vector<std::pair<std::string, size_t>> err_copy_vec (error_messages.begin(), error_messages.end());
    std::sort(err_copy_vec.begin(), err_copy_vec.end(), [](const auto& a, const auto& b) {return a.second > b.second;});
    for (const auto& [message, count] : err_copy_vec)
        std::cout << count << " occorance(s) of message: '" << message << "' " << '\n';
    std::cout << " done " << '\n';
}