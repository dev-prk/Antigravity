#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Student {
public:
    int roll;
    char name[20];
    float marks;
    
    void input() {
        cin >> roll >> name >> marks;
    }
    
    void display() {
        cout << "Roll: " << roll << endl;
        cout << "Name: " << name << endl;
        cout << "Marks: " << marks << endl;
    }
};

int main() {
    int n;
    cin >> n;
    
    ofstream outfile("students.dat", ios::binary);
    for (int i = 0; i < n; i++) {
        Student s;
        s.input();
        outfile.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }
    outfile.close();
    
    int record_num;
    float new_marks;
    cin >> record_num >> new_marks;
    
    if (record_num < 1 || record_num > n) {
        cout << "Record not found" << endl;
        return 0;
    }
    
    fstream file("students.dat", ios::binary | ios::in | ios::out);
    
    // Seek to the record position (record_num - 1 because it's 1-indexed)
    file.seekp((record_num - 1) * sizeof(Student));
    
    // Read the existing record to preserve other fields
    Student updateStudent;
    file.seekg((record_num - 1) * sizeof(Student));
    file.read(reinterpret_cast<char*>(&updateStudent), sizeof(Student));
    
    // Update only the marks
    updateStudent.marks = new_marks;
    
    // Write back the updated record
    file.seekp((record_num - 1) * sizeof(Student));
    file.write(reinterpret_cast<char*>(&updateStudent), sizeof(Student));
    
    file.close();
    
    // Re-read and display the updated record
    ifstream infile("students.dat", ios::binary);
    infile.seekg((record_num - 1) * sizeof(Student));
    Student displayStudent;
    infile.read(reinterpret_cast<char*>(&displayStudent), sizeof(Student));
    infile.close();
    
    cout << "Record Updated Successfully" << endl;
    cout << "Updated Record:" << endl;
    displayStudent.display();
    
    return 0;
}
