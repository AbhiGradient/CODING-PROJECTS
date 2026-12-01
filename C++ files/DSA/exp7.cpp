#include <ctime>
#include <deque>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct PrintJob {
    int jobId;
    string documentName;
    int pages;
    time_t submittedAt;
    time_t printedAt;
};

string formatTime(time_t t) {
    if (t == 0) {
        return "--:--:--";
    }

    const tm* local = localtime(&t);

    ostringstream out;
    out << setfill('0')
        << setw(2) << local->tm_hour << ':'
        << setw(2) << local->tm_min << ':'
        << setw(2) << local->tm_sec;

    return out.str();
}

class PrintSpooler {
private:
    deque<PrintJob> pending;
    vector<PrintJob> processed;
    int nextId = 1;

public:
    // Adds a new print job
    PrintJob addPrintJob(const string& documentName, int pages) {
        if (pages <= 0) {
            throw invalid_argument("A document must have at least one page.");
        }

        PrintJob job{nextId++, documentName, pages, time(nullptr), 0};

        pending.push_back(job);

        cout << "Added: [Job " << job.jobId << "] "
             << job.documentName << " (" << job.pages << " pages)\n";

        return job;
    }

    // Processes the first pending job
    bool processNextJob() {
        if (pending.empty()) {
            cout << "No jobs to process.\n";
            return false;
        }

        PrintJob job = pending.front();
        pending.pop_front();

        job.printedAt = time(nullptr);
        processed.push_back(job);

        cout << "Printing: [Job " << job.jobId << "] "
             << job.documentName << " (" << job.pages << " pages)\n";

        return true;
    }

    // Cancels a pending job using its ID
    bool cancelPrintJob(int jobId) {
        for (auto it = pending.begin(); it != pending.end(); ++it) {
            if (it->jobId == jobId) {
                cout << "Cancelled: [Job " << it->jobId << "] "
                     << it->documentName << " (" << it->pages << " pages)\n";

                pending.erase(it);
                return true;
            }
        }

        cout << "Job " << jobId
             << " is not pending (already printed or doesn't exist).\n";

        return false;
    }

    // Displays pending jobs
    void displayPrintQueue() const {
        cout << "\n--- Print Queue (pending) ---\n";

        if (pending.empty()) {
            cout << "  (empty)\n";
        }

        int position = 1;

        for (const PrintJob& job : pending) {
            cout << "  " << position++ << ". [Job " << job.jobId << "] "
                 << job.documentName << " (" << job.pages << " pages)\n";
        }

        cout << '\n';
    }

    // Displays processed jobs
    void displayProcessedJobs() const {
        cout << "\n--- Processed Jobs ---\n";

        if (processed.empty()) {
            cout << "  (none)\n";
        }

        for (const PrintJob& job : processed) {
            cout << "  [Job " << job.jobId << "] "
                 << job.documentName << " (" << job.pages << " pages) "
                 << " printed at " << formatTime(job.printedAt) << "\n";
        }

        cout << '\n';
    }
};

int main() {
    PrintSpooler spooler;

    spooler.addPrintJob("Quarterly_Report.pdf", 12);
    spooler.addPrintJob("Invoice_0042.docx", 2);
    spooler.addPrintJob("Resume.pdf", 1);
    spooler.addPrintJob("Meeting_Notes.txt", 4);

    spooler.displayPrintQueue();

    spooler.processNextJob();

    spooler.cancelPrintJob(3);
    spooler.cancelPrintJob(1);

    spooler.displayPrintQueue();

    spooler.processNextJob();     
    spooler.processNextJob();
    spooler.processNextJob();

    spooler.displayProcessedJobs();

    return 0;
}