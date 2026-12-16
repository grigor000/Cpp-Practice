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

    bool IsApproved() {
        int count = 0;
        for (const auto& i : Fail_Logs_N) {
            if (i == "LOGIN_FAIL") ++count;
        }

        return count < 3 ? 1 : 0;
    }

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
        std::cout << ".";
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
            std::cout << ip << " Is suspicious! \n";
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
    void ClearTrueLogs() {
        True_Logs.clear();
    }

    void ClearFalseLogs() {
        False_Logs.clear();
    }

    void ClearAllLogs() {
        ClearTrueLogs();
        ClearFalseLogs();
    }

    void GetTrueLogs() {
        for (const auto& i : True_Logs) {
            std::cout << '<' << i << "> Log is valid! \n";
        }
    }
    void GetFalseLogs() {
        for (const auto& i : False_Logs) {
            std::cout << '<' << i << "> Log is invalid! \n";
        }
    }

    bool Analyze(const std::string& Log){
        auto first = Log.find(" ");
        auto last = Log.rfind(" ");

        if (Log.empty() || first == std::string::npos || first != last){
            False_Logs.push_back(Log);
            return 0;
        }

        auto ip = Log.substr(0, first);
        auto state = Log.substr(last + 1, Log.size());
        
        if (state != "LOGIN_FAIL" && state != "LOGIN_OK"){
            False_Logs.push_back(Log);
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
        "192.168.1.10 LOGIN_FAIL",
        "192.168.1.10 LOGIN_FAIL",
        "192.168.1.10 LOGIN_FAIL",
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

    LogAnalyzer.GetFalseLogs();
    std::cout << "<---> \n";
    LogAnalyzer.GetTrueLogs();
}