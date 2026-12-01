#include <iostream>
#include <iomanip>
#include <queue>
#include <stdexcept>
#include <string>

using namespace std;

// Structure to store call details
struct Call {
    string customerID;
    double callTime;
};

class CallCenterQueue {
private:
    queue<Call> calls;

public:
    // a) Add a call to the rear of the queue
    void addCall(const string& customerID, double callTime) {
        if (callTime < 0) {
            throw invalid_argument("Call time cannot be negative.");
        }

        calls.push(Call{customerID, callTime});

        cout << "Call added: Customer " << customerID
             << " (call time: " << fixed << setprecision(2)
             << callTime << " min)\n";
    }

    // b) Answer and remove the first call from the queue
    bool answerCall(Call& answered) {
        if (isQueueEmpty()) {
            cout << "No calls waiting.\n";
            return false;
        }

        answered = calls.front();
        calls.pop();

        cout << "Answering: Customer " << answered.customerID
             << " (call time: " << fixed << setprecision(2)
             << answered.callTime << " min)\n";

        return true;
    }

    // c) Display all waiting calls without removing them
    void viewQueue() const {
        cout << "\n--- Calls in Queue ---\n";

        if (isQueueEmpty()) {
            cout << "  (empty)\n";
        }

        // Use a copy because std::queue cannot be iterated directly
        queue<Call> copy = calls;
        int position = 1;

        while (!copy.empty()) {
            const Call& c = copy.front();

            cout << "  " << position++ << ". Customer " << c.customerID
                 << " (call time: " << fixed << setprecision(2)
                 << c.callTime << " min)\n";

            copy.pop();
        }

        cout << '\n';
    }

    // d) Check whether the queue is empty
    bool isQueueEmpty() const {
        return calls.empty();
    }

    // Return the number of waiting calls
    size_t size() const {
        return calls.size();
    }
};

int main() {
    CallCenterQueue center;

    // Add four calls
    center.addCall("C101", 0.0);
    center.addCall("C102", 1.5);
    center.addCall("C103", 2.0);
    center.addCall("C104", 4.25);

    center.viewQueue();

    // Answer the first call
    Call answered;
    center.answerCall(answered);

    center.viewQueue();

    cout << "Queue empty? "
         << (center.isQueueEmpty() ? "true" : "false") << "\n";

    // Answer the remaining calls
    center.answerCall(answered);   // C102
    center.answerCall(answered);   // C103
    center.answerCall(answered);   // C104
    center.answerCall(answered);   // Queue is empty

    cout << "Queue empty? "
         << (center.isQueueEmpty() ? "true" : "false") << "\n";

    return 0;
}