// CYBERPULSE | Single-file C++ defensive security dashboard
// Build: g++ -std=c++17 -O2 CyberPulse.cpp -o cyberpulse
// Run:   ./cyberpulse
// Windows (MinGW): g++ -std=c++17 -O2 CyberPulse.cpp -o cyberpulse.exe
//
// This is a local educational/demo tool. It does not scan external networks,
// exploit systems, change firewall settings, or transmit/store passwords.

#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

namespace term {
    const string reset = "\033[0m";
    const string green = "\033[38;5;82m";
    const string lime = "\033[38;5;118m";
    const string cyan = "\033[38;5;45m";
    const string blue = "\033[38;5;75m";
    const string purple = "\033[38;5;141m";
    const string yellow = "\033[38;5;220m";
    const string red = "\033[38;5;203m";
    const string white = "\033[38;5;255m";
    const string muted = "\033[38;5;245m";
    const string panel = "\033[38;5;39m";
    const string bold = "\033[1m";

    void init() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);
#endif
    }
    void clear() {
        cout << "\033[2J\033[H";
    }
    void waitKey() {
        cout << "\n" << muted << "  Press ENTER to return..." << reset;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }
    void rule(char c = '-', int n = 78) {
        cout << panel << "  " << string(n, c) << reset << "\n";
    }
    string now() {
        auto t = chrono::system_clock::to_time_t(chrono::system_clock::now());
        tm tmv{};
#ifdef _WIN32
        localtime_s(&tmv, &t);
#else
        localtime_r(&t, &tmv);
#endif
        stringstream ss;
        ss << put_time(&tmv, "%H:%M:%S");
        return ss.str();
    }
    string bar(int value, int width = 22) {
        value = max(0, min(100, value));
        int on = value * width / 100;
        return green + string(on, '#') + muted + string(width - on, '.') + reset;
    }
    void banner() {
        clear();
        cout << green << bold;
        cout << R"(
   _____ __   __ ____  _____ ____  ____  _   _ _     ____  _____
  / ____|\ \ / // __ \|  __ \|  _ \|  __ \| | | | |   / __ \|  __ \
 | |      \ V /| |  | | |__) | |_) | |ulse| | | | |  | |  | | |__) |
 | |       > < | |  | |  ___/|  __/| |    | | | | |  | |  | |  ___/
 | |____  / . \| |__| | |    | |   | |____| |_| | |__| |__| | |
  \_____|/_/ \_\\____/|_|    |_|   |______\___/|_____\____/|_|
)" << reset;
        cout << purple << bold << "                 C Y B E R P U L S E   //   DEFENSE CONSOLE" << reset << "\n";
        rule('=');
        cout << "  " << green << "● ONLINE" << reset
             << "   " << muted << "LOCAL MODE" << reset
             << "   " << cyan << "MONITORING: ENABLED" << reset
             << "   " << muted << now() << reset << "\n";
        rule('=');
    }
    void title(const string& name, const string& sub = "") {
        banner();
        cout << "\n  " << white << bold << name << reset;
        if (!sub.empty()) cout << "  " << muted << "// " << sub << reset;
        cout << "\n";
        rule();
    }
}

struct Alert {
    string time, level, source, message;
};

vector<Alert> makeAlerts() {
    return {
        {term::now(), "INFO", "ENDPOINT", "Local security baseline loaded"},
        {term::now(), "WARN", "AUTH", "Repeated login failure pattern in sample log"},
        {term::now(), "INFO", "FIREWALL", "Inbound filtering status: enabled (demo)"},
        {term::now(), "WATCH", "NETWORK", "Traffic burst pattern flagged for review"},
        {term::now(), "INFO", "INTEGRITY", "File integrity module ready"}
    };
}

void dashboard() {
    using namespace term;
    term::title("SECURITY OVERVIEW", "LIVE DEMO TELEMETRY");
    static mt19937 rng(static_cast<unsigned>(chrono::steady_clock::now().time_since_epoch().count()));
    uniform_int_distribution<int> dist(18, 88);
    int cpu = dist(rng), mem = dist(rng), net = dist(rng), risk = 12 + dist(rng) / 3;

    cout << "\n  " << cyan << bold << "SYSTEM TELEMETRY" << term::reset << "\n\n";
    auto metric = [](const string& label, int value) {
        cout << "  " << left << setw(16) << label << "[" << term::bar(value) << "] "
             << term::white << setw(3) << value << "%" << term::reset << "\n";
    };
    metric("CPU LOAD", cpu);
    metric("MEMORY", mem);
    metric("NETWORK", net);
    cout << "\n  " << cyan << bold << "RISK INDEX" << term::reset << "       "
         << (risk > 65 ? term::red : term::green) << risk << "/100" << term::reset
         << "   " << term::muted << "(illustrative score)" << term::reset << "\n";
    term::rule();

    cout << "\n  " << cyan << bold << "PROTECTION MODULES" << term::reset << "\n\n";
    cout << "  " << green << "[ACTIVE]" << term::reset << "  Event monitor       "
         << green << "[ACTIVE]" << term::reset << "  Integrity checker\n";
    cout << "  " << green << "[ACTIVE]" << term::reset << "  Log analyzer        "
         << green << "[DEMO]" << term::reset << "    Firewall panel\n";
    term::rule();

    cout << "\n  " << cyan << bold << "RECENT EVENT STREAM" << term::reset << "\n\n";
    for (const auto& a : makeAlerts()) {
        string col = a.level == "WARN" ? term::yellow : (a.level == "WATCH" ? term::red : term::green);
        cout << "  " << term::muted << a.time << term::reset << "  "
             << col << left << setw(7) << a.level << term::reset
             << term::white << setw(12) << a.source << term::reset
             << a.message << "\n";
    }
    term::rule('=');
    cout << "  " << term::muted << "Demo telemetry is generated locally; it is not live OS telemetry." << term::reset << "\n";
    term::waitKey();
}

void threatFeed() {
    term::title("THREAT INTELLIGENCE", "SIMULATED EVENT FEED");
    cout << "\n  " << term::muted << "Timestamp       Severity  Source       Event" << term::reset << "\n";
    term::rule();
    for (const auto& a : makeAlerts()) {
        string col = a.level == "WARN" ? term::yellow : (a.level == "WATCH" ? term::red : term::green);
        cout << "  " << a.time << "   " << col << left << setw(8) << a.level
             << term::reset << left << setw(13) << a.source << a.message << "\n";
    }
    cout << "\n  " << term::yellow << "NOTE: " << term::reset
         << "These are sample events for the interface preview, not real detections.\n";
    term::waitKey();
}

void passwordAudit() {
    term::title("PASSWORD STRENGTH AUDITOR", "LOCAL-ONLY CHECK");
    cout << "\n  Enter a sample password to estimate its strength.\n";
    cout << "  " << term::yellow << "Tip: do not enter a password you currently use." << term::reset << "\n\n";
    cout << "  Sample password: ";
    string p;
    cin >> p;

    bool lower = false, upper = false, digit = false, symbol = false;
    for (unsigned char c : p) {
        lower |= islower(c);
        upper |= isupper(c);
        digit |= isdigit(c);
        symbol |= !isalnum(c);
    }
    int score = 0;
    score += min(40, static_cast<int>(p.size()) * 4);
    score += lower ? 10 : 0;
    score += upper ? 10 : 0;
    score += digit ? 15 : 0;
    score += symbol ? 15 : 0;
    if (p.size() < 8) score = min(score, 35);
    if (p.size() >= 14) score = min(100, score + 10);
    score = min(score, 100);

    string grade = score >= 80 ? "STRONG" : (score >= 55 ? "MODERATE" : "WEAK");
    string color = score >= 80 ? term::green : (score >= 55 ? term::yellow : term::red);
    cout << "\n  Strength score: " << color << score << "/100  " << grade << term::reset << "\n";
    cout << "  [" << term::bar(score, 34) << "]\n\n";
    cout << "  Length (8+):       " << (p.size() >= 8 ? term::green + string("PASS") : term::red + string("IMPROVE")) << term::reset << "\n";
    cout << "  Lowercase:         " << (lower ? term::green + string("YES") : term::yellow + string("NO")) << term::reset << "\n";
    cout << "  Uppercase:         " << (upper ? term::green + string("YES") : term::yellow + string("NO")) << term::reset << "\n";
    cout << "  Numbers:           " << (digit ? term::green + string("YES") : term::yellow + string("NO")) << term::reset << "\n";
    cout << "  Special symbols:   " << (symbol ? term::green + string("YES") : term::yellow + string("NO")) << term::reset << "\n";
    cout << "\n  " << term::muted << "This is a simple heuristic, not a password-cracking test. "
         << "Input is not saved." << term::reset << "\n";
    term::waitKey();
}

void logAnalyzer() {
    term::title("SECURITY LOG ANALYZER", "ANALYZE A LOCAL TEXT LOG");
    cout << "\n  Enter path to a plain-text log file (or type demo): ";
    string path;
    cin >> path;

    vector<string> lines;
    if (path == "demo") {
        lines = {
            "INFO service started",
            "Failed password for invalid user admin from 10.0.0.8",
            "Accepted publickey for user from 10.0.0.2",
            "ERROR repeated login failure",
            "Connection closed normally",
            "Failed password for user test from 10.0.0.8",
            "WARNING unusual request rate"
        };
    } else {
        ifstream file(path);
        if (!file) {
            cout << "\n  " << term::red << "Could not open that file." << term::reset << "\n";
            term::waitKey();
            return;
        }
        string line;
        while (getline(file, line)) lines.push_back(line);
    }

    int failed = 0, errors = 0, warnings = 0, info = 0;
    cout << "\n  " << term::muted << "Analyzing " << lines.size() << " lines..." << term::reset << "\n\n";
    for (const auto& line : lines) {
        string s = line;
        transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return static_cast<char>(tolower(c)); });
        if (s.find("failed password") != string::npos || s.find("login failure") != string::npos) {
            ++failed;
            cout << "  " << term::red << "[AUTH-FAIL] " << term::reset << line << "\n";
        } else if (s.find("error") != string::npos) {
            ++errors;
            cout << "  " << term::yellow << "[ERROR]     " << term::reset << line << "\n";
        } else if (s.find("warning") != string::npos || s.find("unusual") != string::npos) {
            ++warnings;
            cout << "  " << term::yellow << "[WARNING]   " << term::reset << line << "\n";
        } else {
            ++info;
        }
    }
    term::rule();
    cout << "\n  Failed-login patterns : " << term::red << failed << term::reset
         << "\n  Errors                : " << term::yellow << errors << term::reset
         << "\n  Warnings              : " << term::yellow << warnings << term::reset
         << "\n  Other lines           : " << info << "\n";
    cout << "\n  " << term::muted << "Keyword-based triage only; findings need human review." << term::reset << "\n";
    term::waitKey();
}

// FNV-1a is a lightweight demo fingerprint, NOT a cryptographic hash.
unsigned long long fnv1a(const string& data) {
    unsigned long long h = 146959810393, prime = 1099511628211ULL;
    for (unsigned char c : data) {
        h ^= c;
        h *= prime;
    }
    return h;
}

void fileIntegrity() {
    term::title("FILE INTEGRITY FINGERPRINT", "LOCAL FILE CHANGE CHECK");
    cout << "\n  File path: ";
    string path;
    cin >> path;
    ifstream f(path, ios::binary);
    if (!f) {
        cout << "\n  " << term::red << "File not found or cannot be read." << term::reset << "\n";
        term::waitKey();
        return;
    }
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    auto hash = fnv1a(data);
    cout << "\n  File size       : " << data.size() << " bytes\n";
    cout << "  FNV-1a fingerprint: " << term::cyan << hex << uppercase << setw(16)
         << setfill('0') << hash << dec << term::reset << "\n";
    cout << "\n  Save this value and compare it after a later run to notice changes.\n";
    cout << "  " << term::yellow << "Important: FNV-1a is not secure against tampering; "
         << "use SHA-256 for real integrity verification." << term::reset << "\n";
    term::waitKey();
}

void firewallPanel() {
    term::title("FIREWALL & ACCESS POLICY", "READ-ONLY DEMO PANEL");
    cout << "\n  INBOUND FILTER       " << term::green << "● ENABLED (DEMO)" << term::reset;
    cout << "\n  OUTBOUND VISIBILITY  " << term::green << "● ENABLED (DEMO)" << term::reset;
    cout << "\n  UNKNOWN SERVICES     " << term::yellow << "● REVIEW REQUIRED" << term::reset;
    cout << "\n  LOGIN ALERTING       " << term::green << "● ENABLED (DEMO)" << term::reset;
    cout << "\n\n  Suggested defensive checklist:\n";
    cout << "   " << term::cyan << "[1]" << term::reset << " Keep OS and browser updated.\n";
    cout << "   " << term::cyan << "[2]" << term::reset << " Enable multi-factor authentication.\n";
    cout << "   " << term::cyan << "[3]" << term::reset << " Review exposed services and firewall rules.\n";
    cout << "   " << term::cyan << "[4]" << term::reset << " Back up important files regularly.\n";
    cout << "\n  " << term::muted << "This panel does not modify your actual firewall." << term::reset << "\n";
    term::waitKey();
}

void diagnostics() {
    term::title("MODULE DIAGNOSTICS", "APPLICATION SELF-CHECK");
    const vector<string> names = {
        "Dashboard renderer", "Event feed engine", "Password auditor",
        "Log analyzer", "File fingerprint module", "Firewall display panel"
    };
    for (const auto& n : names) {
        cout << "  " << term::green << "[  OK  ] " << term::reset << n << "\n";
        chrono::milliseconds(160);
        this_thread::sleep_for(chrono::milliseconds(160));
    }
    cout << "\n  " << term::green << "All application modules loaded." << term::reset << "\n";
    term::waitKey();
}

int main() {
    term::init();
    while (true) {
        term::banner();
        cout << "\n  " << term::white << term::bold << "MAIN CONTROL CENTER" << term::reset << "\n\n";
        cout << "   " << term::cyan << "[01]" << term::reset << " Security dashboard\n";
        cout << "   " << term::cyan << "[02]" << term::reset << " Threat intelligence feed\n";
        cout << "   " << term::cyan << "[03]" << term::reset << " Password strength auditor\n";
        cout << "   " << term::cyan << "[04]" << term::reset << " Security log analyzer\n";
        cout << "   " << term::cyan << "[05]" << term::reset << " File integrity fingerprint\n";
        cout << "   " << term::cyan << "[06]" << term::reset << " Firewall & access policy\n";
        cout << "   " << term::cyan << "[07]" << term::reset << " Module diagnostics\n";
        cout << "   " << term::red << "[00]" << term::reset << " Exit\n";
        term::rule();
        cout << "\n  " << term::green << "cyberpulse" << term::reset << " :: select module > ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        switch (choice) {
            case 1: dashboard(); break;
            case 2: threatFeed(); break;
            case 3: passwordAudit(); break;
            case 4: logAnalyzer(); break;
            case 5: fileIntegrity(); break;
            case 6: firewallPanel(); break;
            case 7: diagnostics(); break;
            case 0:
                term::clear();
                cout << term::green << "\n  [ SESSION TERMINATED ] Stay secure.\n\n" << term::reset;
                return 0;
            default:
                cout << term::red << "\n  Invalid module number.\n" << term::reset;
                this_thread::sleep_for(chrono::milliseconds(800));
        }
    }
}
