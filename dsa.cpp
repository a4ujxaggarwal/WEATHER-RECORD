#include <iostream>
#include <string>
using namespace std;

 
class WeatherRecord {
public:
    string date, city;
    double temperature;
    
    WeatherRecord(string d = "", string c = "", double t = -999.0) 
        : date(d), city(c), temperature(t) {}
    
    bool isEmpty() { return temperature == -999.0; }
    
    void display() {
        if (!isEmpty()) 
            cout << date << " | " << city << " | " << temperature << "°C\n";
    }
};

 
class WeatherStorage {
private:
    WeatherRecord data[5][3];  
    string cities[3] = {"Delhi", "Mumbai", "Chennai"};
    
public:
    WeatherStorage() {
         
        for (int i = 0; i < 5; i++)
            for (int j = 0; j < 3; j++)
                data[i][j] = WeatherRecord();
    }
    
     
    void insert(string date, string city, double temp) {
        int year = stoi(date.substr(6)) - 2020;  
        int cityIdx = -1;
        
        for (int i = 0; i < 3; i++) {
            if (cities[i] == city) { cityIdx = i; break; }
        }
        
        if (year >= 0 && year < 5 && cityIdx != -1) {
            data[year][cityIdx] = WeatherRecord(date, city, temp);
            cout << "Inserted successfully!\n";
        } else {
            cout << "Invalid year or city!\n";
        }
    }
    
    
    void deleteRecord(string city, int year) {
        int yearIdx = year - 2020;
        int cityIdx = -1;
        
        for (int i = 0; i < 3; i++) {
            if (cities[i] == city) { cityIdx = i; break; }
        }
        
        if (yearIdx >= 0 && yearIdx < 5 && cityIdx != -1) {
            data[yearIdx][cityIdx] = WeatherRecord();
            cout << "Deleted successfully!\n";
        } else {
            cout << "Record not found!\n";
        }
    }
    
   
    void retrieve(string city, int year) {
        int yearIdx = year - 2020;
        int cityIdx = -1;
        
        for (int i = 0; i < 3; i++) {
            if (cities[i] == city) { cityIdx = i; break; }
        }
        
        if (yearIdx >= 0 && yearIdx < 5 && cityIdx != -1) {
            if (!data[yearIdx][cityIdx].isEmpty()) {
                cout << "Found: ";
                data[yearIdx][cityIdx].display();
            } else {
                cout << "No data found!\n";
            }
        } else {
            cout << "Invalid input!\n";
        }
    }
    
  
    void rowMajorAccess() {
        cout << "\n--- Row-Major Access ---\n";
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 3; j++) {
                if (!data[i][j].isEmpty()) {
                    cout << "Year " << (2020 + i) << ": ";
                    data[i][j].display();
                }
            }
        }
    }
    
     
    void columnMajorAccess() {
        cout << "\n--- Column-Major Access ---\n";
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < 5; i++) {
                if (!data[i][j].isEmpty()) {
                    cout << cities[j] << ": ";
                    data[i][j].display();
                }
            }
        }
    }
     
    void handleSparseData() {
        int filled = 0, total = 15;
        cout << "\n--- Sparse Data Analysis ---\n";
        
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 3; j++) {
                if (!data[i][j].isEmpty()) filled++;
            }
        }
        
        cout << "Filled: " << filled << "/" << total 
             << " (" << (filled*100/total) << "%)\n";
        cout << "Sparsity: " << ((total-filled)*100/total) << "%\n";
    }
    
    
    void populateArray() {
        insert("01/01/2025", "Delhi", 15.5);
        insert("01/01/2025", "Mumbai", 28.3);
        insert("01/01/2025", "Chennai", 32.1);
        insert("01/01/2025", "Delhi", 12.8);
        cout << "Sample data added!\n";
    }
    
    
    void analyzeComplexity() {
        cout << "\n--- Complexity Analysis ---\n";
        cout << "Insert/Delete/Retrieve: O(1) time, O(1) space\n";
        cout << "Row/Column Access: O(m*n) time, O(1) space\n";
        cout << "Storage: O(m*n) space = " << (5*3) << " records\n";
    }
};

int main() {
    WeatherStorage storage;
    int choice;
    
    cout << "=== Weather Data Storage System ===\n";
    
    do {
        cout << "\n1. Add Sample Data\n2. Insert Record\n3. Delete Record\n";
        cout << "4. Retrieve Record\n5. Row-Major Access\n6. Column-Major Access\n";
        cout << "7. Sparse Data Analysis\n8. Complexity Analysis\n0. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                storage.populateArray();
                break;
            case 2: {
                string date, city;
                double temp;
                cout << "Date (DD/MM/YYYY): "; cin >> date;
                cout << "City: "; cin >> city;
                cout << "Temperature: "; cin >> temp;
                storage.insert(date, city, temp);
                break;
            }
            case 3: {
                string city;
                int year;
                cout << "City: "; cin >> city;
                cout << "Year: "; cin >> year;
                storage.deleteRecord(city, year);
                break;
            }
            case 4: {
                string city;
                int year;
                cout << "City: "; cin >> city;
                cout << "Year: "; cin >> year;
                storage.retrieve(city, year);
                break;
            }
            case 5:
                storage.rowMajorAccess();
                break;
            case 6:
                storage.columnMajorAccess();
                break;
            case 7:
                storage.handleSparseData();
                break;
            case 8:
                storage.analyzeComplexity();
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);
    
    return 0;
} 