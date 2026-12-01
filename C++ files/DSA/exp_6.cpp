#include <algorithm>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

class BrowserNav {
    public:
    explicit BrowserNav (const std::string& homepage = "about:home")
    :  currentPage(homePage) {}

    //visit_new_page
    void visit(const std::string& url) {
        backStack.push(currentPage);
        clearStack(forwardStack);
        currentPage = url;
        std::cout << "Visited: " << url << "\n";

    }

    //back_navigation
    bool back(){
        if (backStack.empty()){
            std::cout << "Cannot go back: no previous page. \n";
            return false;
        }

        forwardStack.push(currentPage);
        currentPage = backStack.top();
        backStack.pop();
        cout << "went back to: " << currentPage << "\n";
        return true;

    }

    //forward Navigation
    bool forward() {
        if(forward)
    }

}