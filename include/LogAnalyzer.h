#pragma once

#include <string>
#include <unordered_map>

class LogAnalyzer 
{
    std::unordered_map<std::string,size_t> result;
    std::unordered_map<std::string,size_t> error_messages; 
    
public:
    LogAnalyzer() = default;
    bool Analyze(const std::string& fpath);
    void PrintResult() const;
};