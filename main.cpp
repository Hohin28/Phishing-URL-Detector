#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;
// Check if domain is an IP address
bool isIPAddress(const string& domain) {
    for (char c : domain) {
        if (!(isdigit(c) || c == '.')) {
            return false;
        }
    }
    return true;
}
// Count dots in domain
int countDots(const string& domain) {
    int count = 0;
    for (char c : domain) {
        if (c == '.') count++;
    }
    return count;
}
// Check for suspicious keywords
bool containsKeyword(const string& url, const vector<string>& keywords) {
    for (const string& word : keywords) {
        if (url.find(word) != string::npos) {
            return true;
        }
    }
    return false;
}
// Check for URL shorteners
bool isShortener(const string& domain) {
    vector<string> shorteners = {"bit.ly", "tinyurl", "t.co"};
    for (const string& s : shorteners) {
        if (domain.find(s) != string::npos) {
            return true;
        }
    }
    return false;
}
int main() {
    while (true) {
        string inputURL;

        cout << "\nEnter URL (type exit to quit): ";
        cin >> inputURL;

        if (inputURL == "exit") {
            break;
        }

        string url = inputURL;
        string protocol = "unknown";
        string domain = "";

        // Extract protocol
        size_t pos = url.find("://");
        if (pos != string::npos) {
            protocol = url.substr(0, pos);
            url = url.substr(pos + 3);
        }

        // Extract domain
        pos = url.find("/");
        if (pos != string::npos) {
            domain = url.substr(0, pos);
        } else {
            domain = url;
        }

        // Feature checks
        bool useHTTPS = (protocol == "https");
        bool ipDomain = isIPAddress(domain);
        int urlLength = inputURL.length();
        int dotCount = countDots(domain);

        vector<string> keywords = {"login", "verify", "secure", "update", "account", "bank", "free"};
        bool hasKeyword = containsKeyword(inputURL, keywords);
        bool shortURL = isShortener(domain);

        int score = 0;

        // Scoring
        if (!useHTTPS) score += 20;
        if (ipDomain) score += 30;
        if (hasKeyword) score += 10;
        if (dotCount > 3) score += 15;
        if (shortURL) score += 25;
        if (urlLength > 75) score += 10;

        // Output
        cout << "\n--- ANALYSIS ---\n";
        cout << "URL: " << inputURL << endl;
        cout << "Score: " << score << endl;

        cout << "\nReasons:\n";
        if (!useHTTPS) cout << "- No HTTPS (insecure connection)\n";
        if (ipDomain) cout << "- Uses IP address instead of domain\n";
        if (hasKeyword) cout << "- Contains suspicious keywords\n";
        if (dotCount > 3) cout << "- Too many subdomains\n";
        if (shortURL) cout << "- URL shortener detected\n";
        if (urlLength > 75) cout << "- URL is too long\n";

        // Final classification
        cout << "\nVerdict: ";
        if (score <= 20)
            cout << "SAFE\n";
        else if (score <= 50)
            cout << "SUSPICIOUS\n";
        else
            cout << "PHISHING\n";
    }

    return 0;
}