#include <iostream>
#include <string>

// Node representing a student record
struct StudentNode {
    int rollNumber;
    std::string name;
    StudentNode* next;

    // Constructor for easy initialization
    StudentNode(int roll, std::string studentName) {
        rollNumber = roll;
        name = studentName;
        next = nullptr;
    }
};

// Class handling CRUD operations via Linked List
class StudentManagement {
private:
    StudentNode* head;

public:
    StudentManagement() {
        head = nullptr;
    }

    // Helper: Check if roll number already exists
    bool rollNumberExists(int roll) {
        StudentNode* temp = head;
        while (temp != nullptr) {
            if (temp->rollNumber == roll) return true;
            temp = temp->next;
        }
        return false;
    }

    // 1. CREATE: Add new student at the end
    void createStudent(int roll, std::string name) {
        if (rollNumberExists(roll)) {
            std::cout << "\nError: Student with Roll Number " << roll << " already exists!\n";
            return;
        }

        StudentNode* newNode = new StudentNode(roll, name);
        if (head == nullptr) {
            head = newNode;
        } else {
            StudentNode* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        std::cout << "Student record created successfully.\n";
    }

    // 2. READ: Display all student records
    void displayAllStudents() {
        if (head == nullptr) {
            std::cout << "\nNo student records found.\n";
            return;
        }

        StudentNode* temp = head;
        std::cout << "\n--- Student Records ---\n";
        while (temp != nullptr) {
            std::cout << "Roll No: " << temp->rollNumber << " | Name: " << temp->name << "\n";
            temp = temp->next;
        }
        std::cout << "-----------------------\n";
    }

    // 2. READ: Search a specific student
    void searchStudent(int roll) {
        StudentNode* temp = head;
        while (temp != nullptr) {
            if (temp->rollNumber == roll) {
                std::cout << "\nRecord Found:\n";
                std::cout << "Roll No: " << temp->rollNumber << "\nName: " << temp->name << "\n";
                return;
            }
            temp = temp->next;
        }
        std::cout << "\nError: Student with Roll Number " << roll << " not found.\n";
    }

    // 3. UPDATE: Modify a student's name
    void updateStudent(int roll, std::string newName) {
        StudentNode* temp = head;
        while (temp != nullptr) {
            if (temp->rollNumber == roll) {
                temp->name = newName;
                std::cout << "Record updated successfully.\n";
                return;
            }
            temp = temp->next;
        }
        std::cout << "\nError: Student with Roll Number " << roll << " not found.\n";
    }

    // 4. DELETE: Remove student by roll number
    void deleteStudent(int roll) {
        if (head == nullptr) {
            std::cout << "\nList is empty. Nothing to delete.\n";
            return;
        }

        // Case 1: Node to delete is the head node
        if (head->rollNumber == roll) {
            StudentNode* temp = head;
            head = head->next;
            delete temp;
            std::cout << "Record deleted successfully.\n";
            return;
        }

        // Case 2: Node to delete is somewhere in between or at the end
        StudentNode* prev = head;
        StudentNode* curr = head->next;

        while (curr != nullptr) {
            if (curr->rollNumber == roll) {
                prev->next = curr->next;
                delete curr;
                std::cout << "Record deleted successfully.\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        std::cout << "\nError: Student with Roll Number " << roll << " not found.\n";
    }

    // Destructor to deallocate memory when program closes
    ~StudentManagement() {
        StudentNode* curr = head;
        while (curr != nullptr) {
            StudentNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
    }
};

int main() {
    StudentManagement sms;
    int choice, roll;
    std::string name;

    do {
        std::cout << "\n===== Student Management System =====";
        std::cout << "\n1. Create Student Record (C)";
        std::cout << "\n2. Display All Students  (R)";
        std::cout << "\n3. Search Student Record (R)";
        std::cout << "\n4. Update Student Record (U)";
        std::cout << "\n5. Delete Student Record (D)";
        std::cout << "\n6. Exit";
        std::cout << "\nEnter choice (1-6): ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Enter Roll Number: ";
                std::cin >> roll;
                std::cin.ignore(); // Clear newline buffer
                std::cout << "Enter Student Name: ";
                std::getline(std::cin, name);
                sms.createStudent(roll, name);
                break;
            case 2:
                sms.displayAllStudents();
                break;
            case 3:
                std::cout << "Enter Roll Number to Search: ";
                std::cin >> roll;
                sms.searchStudent(roll);
                break;
            case 4:
                std::cout << "Enter Roll Number to Update: ";
                std::cin >> roll;
                std::cin.ignore();
                std::cout << "Enter New Student Name: ";
                std::getline(std::cin, name);
                sms.updateStudent(roll, name);
                break;
            case 5:
                std::cout << "Enter Roll Number to Delete: ";
                std::cin >> roll;
                sms.deleteStudent(roll);
                break;
            case 6:
                std::cout << "Exiting program. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice! Please select between 1 and 6.\n";
        }
    } while (choice != 6);

    return 0;
} 