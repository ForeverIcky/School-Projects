// Devin Moon
// Project Three, 12/11/2026

#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

class ItemTracker {
private:
    // The normalized key makes searches case-insensitive. The display name
    // preserves the spelling of the first occurrence in the input file.
    struct ItemRecord {
        std::string displayName;
        int frequency = 0;
    };

    std::map<std::string, ItemRecord> itemFrequencies;
    std::string inputFileName;
    std::string backupFileName;

    // Convert a word to lowercase so "Apple" and "APPLE" are treated alike.
    std::string normalize(const std::string& item) const {
        std::string normalized = item;
        for (char& character : normalized) {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }
        return normalized;
    }

    // Read one whitespace-delimited item per record and accumulate counts.
    bool loadItems() {
        std::ifstream inputFile(inputFileName);
        if (!inputFile.is_open()) {
            std::cerr << "Error: Could not open " << inputFileName << ".\n"
                      << "Place the input file in the same folder as the program.\n";
            return false;
        }

        std::string item;
        while (inputFile >> item) {
            const std::string key = normalize(item);
            auto result = itemFrequencies.emplace(key, ItemRecord{item, 0});
            ++(result.first->second.frequency);
        }

        if (inputFile.bad()) {
            std::cerr << "Error: A problem occurred while reading "
                      << inputFileName << ".\n";
            return false;
        }
        return true;
    }

    // Create the required backup automatically before displaying the menu.
    bool writeBackup() const {
        std::ofstream outputFile(backupFileName);
        if (!outputFile.is_open()) {
            std::cerr << "Error: Could not create " << backupFileName << ".\n";
            return false;
        }

        for (const auto& entry : itemFrequencies) {
            outputFile << entry.second.displayName << " "
                       << entry.second.frequency << '\n';
        }

        if (!outputFile) {
            std::cerr << "Error: Could not finish writing "
                      << backupFileName << ".\n";
            return false;
        }
        return true;
    }

    void displayMenu() const {
        std::cout << "\n========== Corner Grocer ==========\n"
                  << "1. Search for an item\n"
                  << "2. Display all item frequencies\n"
                  << "3. Display item-frequency histogram\n"
                  << "4. Exit\n"
                  << "Enter your choice (1-4): ";
    }

    void searchForItem() const {
        std::string item;
        std::cout << "Enter the item to search for: ";
        std::cin >> item;

        const auto found = itemFrequencies.find(normalize(item));
        if (found == itemFrequencies.end()) {
            std::cout << item << " was not found (frequency: 0).\n";
        } else {
            std::cout << found->second.displayName << " appears "
                      << found->second.frequency << " time(s).\n";
        }
    }

    void displayFrequencies() const {
        std::cout << "\nItem frequencies:\n";
        for (const auto& entry : itemFrequencies) {
            std::cout << std::left << std::setw(18)
                      << entry.second.displayName
                      << entry.second.frequency << '\n';
        }
    }

    void displayHistogram() const {
        std::cout << "\nItem frequency histogram:\n";
        for (const auto& entry : itemFrequencies) {
            std::cout << std::left << std::setw(18)
                      << entry.second.displayName
                      << std::string(entry.second.frequency, '*') << '\n';
        }
    }

public:
    // Public constructor and run method provide the program's interface.
    ItemTracker(const std::string& inputName, const std::string& backupName)
        : inputFileName(inputName), backupFileName(backupName) {}

    void run() {
        if (!loadItems()) {
            return;
        }

        if (!writeBackup()) {
            std::cerr << "The program will continue, but the backup was not saved.\n";
        } else {
            std::cout << "Backup created: " << backupFileName << '\n';
        }

        int choice = 0;
        while (true) {
            displayMenu();

            if (!(std::cin >> choice)) {
                if (std::cin.eof()) {
                    std::cout << "\nInput ended. Exiting program.\n";
                    break;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input. Please enter a number from 1 to 4.\n";
                continue;
            }

            switch (choice) {
            case 1:
                searchForItem();
                break;
            case 2:
                displayFrequencies();
                break;
            case 3:
                displayHistogram();
                break;
            case 4:
                std::cout << "Thank you for using Corner Grocer. Goodbye!\n";
                return;
            default:
                std::cout << "Invalid choice. Please enter a number from 1 to 4.\n";
                break;
            }
        }
    }
};

int main() {
    // The input and backup files are expected beside the executable.
    ItemTracker tracker("CS210_Project_Three_Input_File.txt", "frequency.dat");
    tracker.run();
    return 0;
}
