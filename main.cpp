#include <iostream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    string branch;
    float cgpa;
    float package;
};

// Array to store student records
Student s[100];
int n = 0;

// Insert student details
void addStudent() {
    cout << "\nEnter Roll Number: ";
    cin >> s[n].roll;

    cout << "Enter Name: ";
    cin >> s[n].name;

    cout << "Enter Branch: ";
    cin >> s[n].branch;

    cout << "Enter CGPA: ";
    cin >> s[n].cgpa;

    cout << "Enter Package (LPA): ";
    cin >> s[n].package;

    n++;
    cout << "\nStudent Added Successfully!\n";
}

// Display all students
void displayStudents() {
    if (n == 0) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n--- Student Records ---\n";

    for (int i = 0; i < n; i++) {
        cout << "\nRoll No: " << s[i].roll;
        cout << "\nName: " << s[i].name;
        cout << "\nBranch: " << s[i].branch;
        cout << "\nCGPA: " << s[i].cgpa;
        cout << "\nPackage: " << s[i].package << " LPA\n";
    }
}

// Sorting using Bubble Sort
void sortStudents() {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].package < s[j + 1].package) {
                Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    cout << "\nStudents sorted by package (Highest to Lowest).\n";
    displayStudents();
}

// Searching using Linear Search
void searchStudent() {
    int roll;
    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    for (int i = 0; i < n; i++) {
        if (s[i].roll == roll) {
            cout << "\nStudent Found!";
            cout << "\nName: " << s[i].name;
            cout << "\nBranch: " << s[i].branch;
            cout << "\nCGPA: " << s[i].cgpa;
            cout << "\nPackage: " << s[i].package << " LPA\n";
            return;
        }
    }

    cout << "\nStudent Not Found!\n";
}

// BST Node
struct Node {
    Student data;
    Node* left;
    Node* right;
};

// Create BST node
Node* createNode(Student st) {
    Node* newNode = new Node;
    newNode->data = st;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Insert into BST using Roll Number
Node* insertBST(Node* root, Student st) {
    if (root == NULL)
        return createNode(st);

    if (st.roll < root->data.roll)
        root->left = insertBST(root->left, st);
    else if (st.roll > root->data.roll)
        root->right = insertBST(root->right, st);

    return root;
}

// Search in BST
Node* searchBST(Node* root, int roll) {
    if (root == NULL || root->data.roll == roll)
        return root;

    if (roll < root->data.roll)
        return searchBST(root->left, roll);

    return searchBST(root->right, roll);
}

// Display BST using Inorder Traversal
void inorder(Node* root) {
    if (root == NULL)
        return;

    inorder(root->left);

    cout << "\nRoll: " << root->data.roll;
    cout << " | Name: " << root->data.name;
    cout << " | Package: " << root->data.package << " LPA";

    inorder(root->right);
}

// Main Function
int main() {
    Node* root = NULL;
    int choice, roll;

    do {
        cout << "\n\n===== COLLEGE PLACEMENT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Sort Students by Package";
        cout << "\n4. Search Student (Linear Search)";
        cout << "\n5. Insert Students into BST";
        cout << "\n6. Search Student (BST)";
        cout << "\n7. Display BST Records";
        cout << "\n8. Exit";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                if (n < 100)
                    addStudent();
                else
                    cout << "\nStudent storage is full!\n";
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                sortStudents();
                break;

            case 4:
                searchStudent();
                break;

            case 5:
                root = NULL;
                for (int i = 0; i < n; i++)
                    root = insertBST(root, s[i]);
                cout << "\nStudents inserted into BST!\n";
                break;

            case 6:
                cout << "\nEnter Roll Number: ";
                cin >> roll;

                {
                    Node* result = searchBST(root, roll);

                    if (result != NULL) {
                        cout << "\nStudent Found!";
                        cout << "\nName: " << result->data.name;
                        cout << "\nBranch: " << result->data.branch;
                        cout << "\nPackage: " << result->data.package << " LPA\n";
                    }
                    else {
                        cout << "\nStudent Not Found!\n";
                    }
                }
                break;

            case 7:
                cout << "\n--- BST Records (Sorted by Roll Number) ---\n";
                inorder(root);
                break;

            case 8:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}