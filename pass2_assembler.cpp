#include <iostream>      // For displaying output
#include <fstream>       // For reading symtab, littab, and intermediate files
#include <sstream>       // For splitting/parsing lines
#include <unordered_map> // For symbol/literal tables
#include <string>        // For handling strings
using namespace std;

struct Symbol {
    string name;
    int address;
};

struct Literal {
    string literal;
    int address;
};

int main() {
    ifstream symtab("symtab.txt");
    ifstream littab("littab.txt");
    ifstream ic("intermediate.txt");
    ofstream output("machinecode.txt");

    if (!symtab || !littab || !ic) {
        cout << "Error: Missing input files from Pass 1!" << endl;
        return 1;
    }

    unordered_map<int, Symbol> symTable;
    unordered_map<int, Literal> litTable;

    // --- Read Symbol Table ---
    int no, addr;
    string name, temp;
    while (getline(symtab, temp)) {
        stringstream ss(temp);
        ss >> no >> name >> addr;
        symTable[no] = {name, addr};
    }

    // --- Read Literal Table ---
    while (getline(littab, temp)) {
        string lit;
        int litaddr;
        stringstream ss(temp);
        ss >> no >> lit >> litaddr;
        litTable[no] = {lit, litaddr};
    }

    cout << "----- MACHINE CODE -----" << endl;
    output << "----- MACHINE CODE -----" << endl;

    // --- Read Intermediate Code ---
    while (getline(ic, temp)) {
        if (temp.empty()) continue;

        stringstream ss(temp);
        string lc;
        ss >> lc;

        // Skip assembler directives
        if (temp.find("(AD") != string::npos)
            continue;

        cout << lc << " ";
        output << lc << " ";

        // Extract tokens like (IS,04)(R,1)(S,1)
        if (temp.find("(IS") != string::npos) {
            size_t pos = temp.find("(IS,");
            string opcode = temp.substr(pos + 4, 2);
            cout << opcode << " ";
            output << opcode << " ";

            // Register (optional)
            pos = temp.find("(R,");
            if (pos != string::npos) {
                string reg = temp.substr(pos + 3, 1);
                cout << reg << " ";
                output << reg << " ";
            } else {
                cout << "0 ";      // if no register
                output << "0 ";
            }

            // Symbol reference
            pos = temp.find("(S,");
            if (pos != string::npos) {
                int symIndex = stoi(temp.substr(pos + 3, temp.size() - pos - 4));
                cout << symTable[symIndex].address;
                output << symTable[symIndex].address;
            }

            // Literal reference
            pos = temp.find("(L,");
            if (pos != string::npos) {
                int litIndex = stoi(temp.substr(pos + 3, temp.size() - pos - 4));
                cout << litTable[litIndex].address;
                output << litTable[litIndex].address;
            }

            cout << endl;
            output << endl;
        }
        else if (temp.find("(DL,01)") != string::npos) {
            // Define constant
            size_t pos = temp.find("(C,");
            string val = temp.substr(pos + 3, temp.size() - pos - 4);
            cout << "00 0 " << val << endl;
            output << "00 0 " << val << endl;
        }
        else if (temp.find("(DL,02)") != string::npos) {
            // Define storage
            size_t pos = temp.find("(C,");
            string val = temp.substr(pos + 3, temp.size() - pos - 4);
            cout << "00 0 " << val << endl;
            output << "00 0 " << val << endl;
        }
    }

    cout << "✅ Machine code generated in machinecode.txt" << endl;
    return 0;
}
