#include <algorithm>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

class BrowserNavigator {
public:
    explicit BrowserNavigator(const string& homePage = "about:home")
        : currentPage(homePage) {}

    void visit(const string& url) {
        backStack.push(currentPage);
        clearStack(forwardStack);
        currentPage = url;
        cout << "Visited: " << url << "\n";
    }

    bool back() {
        if (backStack.empty()) {
            cout << "Cannot go back: no previous page.\n";
            return false;
        }

        forwardStack.push(currentPage);
        currentPage = backStack.top();
        backStack.pop();

        cout << "Went back to: " << currentPage << "\n";
        return true;
    }

    bool forward() {
        if (forwardStack.empty()) {
            cout << "Cannot go forward: no next page.\n";
            return false;
        }

        backStack.push(currentPage);
        currentPage = forwardStack.top();
        forwardStack.pop();

        cout << "Went forward to: " << currentPage << "\n";
        return true;
    }

    const string& displayCurrent() const {
        cout << "Current page: " << currentPage << "\n";
        return currentPage;
    }

    void displayHistory() const {
        vector<string> backItems = contentsBottomToTop(backStack);
        vector<string> forwardItems = contentsTopToBottom(forwardStack);

        cout << "\n----- Navigation History -----\n";
        cout << "Back stack (bottom -> top): " << formatList(backItems) << "\n";
        cout << "Current page: " << currentPage << "\n";
        cout << "Forward stack (top -> bottom): "
             << formatList(forwardItems) << "\n";
        cout << "------------------------------\n\n";
    }

private:
    stack<string> backStack;
    stack<string> forwardStack;
    string currentPage;

    // Clears a stack.
    static void clearStack(stack<string>& s) {
        stack<string> empty;
        s.swap(empty);
    }

    static vector<string> contentsTopToBottom(stack<string> copy) {
        vector<string> items;

        while (!copy.empty()) {
            items.push_back(copy.top());
            copy.pop();
        }

        return items;
    }

    static vector<string> contentsBottomToTop(stack<string> copy) {
        vector<string> items = contentsTopToBottom(copy);
        reverse(items.begin(), items.end());

        return items;
    }

    static string formatList(const vector<string>& items) {
        if (items.empty()) {
            return "[empty]";
        }

        string out = "[";

        for (size_t i = 0; i < items.size(); ++i) {
            out += items[i];

            if (i + 1 < items.size()) {
                out += ", ";
            }
        }

        out += "]";
        return out;
    }
};

// Demonstration of browser navigation.
void runDemo() {
    BrowserNavigator nav("www.youtube.com");

    nav.visit("www.facebook.com");
    nav.visit("www.chatgpt.com");
    nav.visit("www.amazon.com");

    nav.displayCurrent();
    nav.displayHistory();

    nav.back();
    nav.back();
    nav.displayHistory();

    nav.forward();
    nav.displayHistory();

    nav.visit("blog.example.com");
    nav.displayHistory();

    nav.forward();
    nav.back();
    nav.back();
    nav.back();
    nav.back();

    nav.displayHistory();
}

// Interactive menu-driven simulator.
void runInteractive() {
    BrowserNavigator nav;

    const string menu =
        "\n1. Visit new page\n"
        "2. Back\n"
        "3. Forward\n"
        "4. Display current page\n"
        "5. Display navigation history\n"
        "6. Exit\n";

    while (true) {
        cout << menu << "Choose an option: ";

        string choice;

        if (!getline(cin, choice)) {
            break;
        }

        const auto first = choice.find_first_not_of(" \t\r\n");

        choice = (first == string::npos)
            ? ""
            : choice.substr(first, choice.find_last_not_of(" \t\r\n") - first + 1);

        if (choice == "1") {
            cout << "Enter URL: ";

            string url;
            getline(cin, url);

            const auto start = url.find_first_not_of(" \t\r\n");

            if (start == string::npos) {
                cout << "URL cannot be empty.\n";
            } else {
                url = url.substr(start, url.find_last_not_of(" \t\r\n") - start + 1);
                nav.visit(url);
            }
        }
        else if (choice == "2") {
            nav.back();
        }
        else if (choice == "3") {
            nav.forward();
        }
        else if (choice == "4") {
            nav.displayCurrent();
        }
        else if (choice == "5") {
            nav.displayHistory();
        }
        else if (choice == "6") {
            cout << "Exiting browser simulation.\n";
            break;
        }
        else {
            cout << "Invalid option. Please try again.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--interactive") {
        runInteractive();
    }
    else {
        runDemo();
    }

    return 0;
}