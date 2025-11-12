#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

struct MNTEntry {
    string name;
    int pp, kp, mdtp, kpdtp;
};

struct KPDTEntry {
    string param, default_val;
};

vector<MNTEntry> MNT;
vector<KPDTEntry> KPDTAB;
vector<string> MDT;
vector<vector<string>> PNTAB_LIST;

// 🔹 Load MNT
void loadMNT() {
    ifstream fin("MNT.txt");
    string line;
    getline(fin, line); // skip header
    while (getline(fin, line)) {
        stringstream ss(line);
        MNTEntry m;
        ss >> m.name >> m.pp >> m.kp >> m.mdtp >> m.kpdtp;
        MNT.push_back(m);
    }
    fin.close();
}

// 🔹 Load KPDTAB
void loadKPDTAB() {
    ifstream fin("KPDTAB.txt");
    string line;
    getline(fin, line); // skip header
    while (getline(fin, line)) {
        KPDTEntry k;
        string idx;
        stringstream ss(line);
        ss >> idx >> k.param >> k.default_val;
        if (!k.param.empty())
            KPDTAB.push_back(k);
    }
    fin.close();
}

// 🔹 Load MDT
void loadMDT() {
    ifstream fin("MDT.txt");
    string line;
    while (getline(fin, line)) {
        string idx, instr;
        stringstream ss(line);
        ss >> idx;
        getline(ss, instr);
        if (!instr.empty() && instr[0] == '\t') instr.erase(0, 1);
        MDT.push_back(instr);
    }
    fin.close();
}

// 🔹 Expand macros
void pass2(string input_file) {
    ifstream fin(input_file);
    ofstream fout("ExpandedCode.txt");

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string name;
        ss >> name;

        // Check if this line is a macro call
        int mIndex = -1;
        for (int i = 0; i < MNT.size(); i++) {
            if (MNT[i].name == name) {
                mIndex = i;
                break;
            }
        }

        // If not a macro call, copy as-is
        if (mIndex == -1) {
            fout << line << endl;
            continue;
        }

        // Macro call detected
        vector<string> actual_params;
        string temp;
        while (getline(ss, temp, ',')) {
            if (!temp.empty() && temp[0] == ' ')
                temp.erase(0, 1);
            actual_params.push_back(temp);
        }

        // Prepare APTAB (Argument Parameter Table)
        unordered_map<string, string> APTAB;
        int kpIndex = MNT[mIndex].kpdtp - 1;

        // Default values from KPDTAB
        for (int k = 0; k < MNT[mIndex].kp; k++) {
            APTAB[KPDTAB[kpIndex + k].param] = KPDTAB[kpIndex + k].default_val;
        }

        // Positional params overwrite defaults
        for (int p = 0; p < actual_params.size(); p++) {
            APTAB["&ARG" + to_string(p + 1)] = actual_params[p];
        }

        // Expand macro from MDT
        int mdtp = MNT[mIndex].mdtp - 1;
        for (int i = mdtp + 1; i < MDT.size() && MDT[i] != "MEND"; i++) {
            string expanded = MDT[i];

            // Replace parameters with actual arguments
            for (auto &a : APTAB) {
                size_t pos;
                while ((pos = expanded.find(a.first)) != string::npos) {
                    expanded.replace(pos, a.first.length(), a.second);
                }
            }

            fout << expanded << endl;
        }
    }

    fin.close();
    fout.close();
    cout << "✅ PASS-2 complete. Expanded code written to ExpandedCode.txt\n";
}

int main() {
    loadMNT();
    loadKPDTAB();
    loadMDT();
    pass2("program_input.txt");
    return 0;
}
