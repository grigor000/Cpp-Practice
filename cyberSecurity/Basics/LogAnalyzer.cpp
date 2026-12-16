#include <iostream>
#include <vector>
#include <string>

class IpStatus{
private:
    std::string ip;

    int m;
    int n;

    std::vector <std::string> Fail_Logs_N = {};
    std::vector <std::string> Fail_Logs_M = {};
    bool Suspicious = false;
public:
    IpStatus(int N, int M, std::string IP) : n(N), m(M), ip(IP) {}

    const std::string& GetIP() const {
        return ip;
    }

    bool IsSuspicious(const std::vector <std::string>& logs, int& x) {
        int c = 0;

        for (const auto& i : logs) {
            if (i == "LOGIN_FAIL") c++;
        }

        return c >= x ? true : false;
    }

    void Login(const std::string& state){
        Fail_Logs_M.push_back(state);
        Fail_Logs_N.push_back(state);

        if (Suspicious) {
            Fail_Logs_M.clear();
            Fail_Logs_N.clear();
            return;   
        }

        if (state == "LOGIN_OK") {
            Fail_Logs_N.clear();
            Suspicious = IsSuspicious(Fail_Logs_M, m);
        }else {
            Suspicious = IsSuspicious(Fail_Logs_N, n);
            if (!Suspicious) Suspicious = IsSuspicious(Fail_Logs_M, m);
        }

        if (Suspicious) {
            std::cout << "IP <" << ip << "> is suspicious! \n";
        }
    }

    ~IpStatus() {}
};

class Analyzer{
private:
    std::vector<std::string> True_Logs = {};   
    std::vector<std::string> False_Logs = {};  
    std::vector<IpStatus> Log_Statuses = {};
public:
    bool IsValidIPv4(const std::string& ip) {
        int parts = 0;                       
        std::string::size_type start = 0;   

        while (true) {
            auto dot = ip.find('.', start); 

            std::string part = ip.substr(start, dot == std::string::npos ? std::string::npos : dot - start);
            if (part.empty() || part.size() > 3) return false;
            int value = 0;
                for (char c : part) {
                    if (c < '0' || c > '9') return false;
                    value = value * 10 + (c - '0');
                }

            if (value > 255) return false;

            ++parts;
            if (dot == std::string::npos) break;  
            start = dot + 1;                     
        }
        return parts == 4;  // ровно четыре части
    }

    bool Analyze(const std::string& Log){
        auto first = Log.find(" ");
        auto last = Log.rfind(" ");

        if (Log.empty() || first == std::string::npos || first != last){
            return 0;
        }

        auto ip = Log.substr(0, first);
        auto state = Log.substr(last + 1, Log.size());
        
        if (!IsValidIPv4(ip) || (state != "LOGIN_FAIL" && state != "LOGIN_OK")){
            return 0;
        }


        IpStatus* target = nullptr;

        for (auto& status : Log_Statuses) {
            if (status.GetIP() == ip) {
                target = &status;
                break;
            }
        }

        if (target == nullptr) {
            Log_Statuses.push_back(IpStatus(3, 5, ip));
            target = &Log_Statuses.back();
        }

        target->Login(state);

        return 1;
    }
};

int main() {
    std::vector <std::string> Logs = {
        " LOGIN_FAIL",
        " LOGIN_FAIL",
        " LOGIN_FAIL",
        " LOGIN_FAIL",
        " LOGIN_FAIL",
        "192.1681.10 LOGIN_FAIL",
        "1928.1.10 LOGIN_FAIL",
        "1921.168.1.10 LOGIN_FAIL",
        "192.168.1.15 LOGIN_OK",
        "10.0.0.5 LOGIN_FAIL",
        "10.0.0.5 LOGIN_FAIL",
        "10.0.0.5 LOGIN_FAIL",
        "10.0.0.5 LOGIN_FAIL",
        "10.0.0.5 LOGIN_OK",
        "bad_line_without_ip",
        "",
        "192.168.1.20 LOGIN_FAIL extra_word",
        "192.168.1.25 login_fail",
    };

    Analyzer LogAnalyzer;

    for (const auto& i : Logs){
        LogAnalyzer.Analyze(i);
    }
}