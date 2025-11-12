#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct MNTEntry {
    string name;
    int pp, kp;
    int mdt_index;
    int kpdt_index;
};

struct KPDTEntry {
    string param, default_val;
};

vector<MNTEntry> MNT;
vector<vector<string>> PNTAB_LIST;   // PNTAB for all macros
vector<KPDTEntry> KPDTAB;
vector<string> MDT;

void pass1(string filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Cannot open file.\n";
        return;
    }

    string line;
    bool inside = false;
    vector<string> curr_pntab;

    while (getline(fin, line)) {
        if (line == "MACRO") {
            inside = true;
            curr_pntab.clear();
            continue;
        }

        if (inside) {
            if (line == "MEND") {
                MDT.push_back("MEND");
                inside = false;
                PNTAB_LIST.push_back(curr_pntab);
                continue;
            }

            stringstream ss(line);
            string name;
            ss >> name;

            MNTEntry m;
            m.name = name;
            m.mdt_index = MDT.size();
            m.kpdt_index = KPDTAB.size();

            string rest;
            getline(ss, rest);

            stringstream ps(rest);
            string param;
            int PP = 0, KP = 0;

            while (getline(ps, param, ',')) {
                while (param.size() > 0 && param[0] == ' ')
                    param.erase(0, 1);

                size_t eq = param.find('=');

                if (eq == string::npos) {
                    curr_pntab.push_back(param);
                    PP++;
                } else {
                    string key = param.substr(0, eq);
                    string val = param.substr(eq + 1);
                    curr_pntab.push_back(key);
                    KPDTAB.push_back({key, val});
                    KP++;
                }
            }

            m.pp = PP;
            m.kp = KP;
            MNT.push_back(m);

            while (getline(fin, line)) {
                if (line == "MEND") {
                    MDT.push_back("MEND");
                    inside = false;
                    PNTAB_LIST.push_back(curr_pntab);
                    break;
                }
                MDT.push_back(line);
            }
        }
    }
    fin.close();
}

int main() {

    pass1("macro_input.txt");

    ofstream f1("MNT.txt");
    f1 << "NAME\tPP\tKP\tMDTP\tKPDTP\n";
    for (auto &m : MNT)
        f1 << m.name << "\t" << m.pp << "\t" << m.kp << "\t"
           << m.mdt_index +1 << "\t" << m.kpdt_index +1 << endl;
    f1.close();

    ofstream f2("PNTAB.txt");
    for (int i = 0; i < MNT.size(); i++) {
        f2 << "PNTAB for " << MNT[i].name << ":\n";
        for (int j = 0; j < PNTAB_LIST[i].size(); j++)
            f2 << j + 1 << "\t" << PNTAB_LIST[i][j] << endl;
        f2 << endl;
    }
    f2.close();

    ofstream f3("KPDTAB.txt");
    f3 << "IDX\tPARAM\tDEFAULT\n";
    for (int i = 0; i < KPDTAB.size(); i++)
        f3 << i + 1 << "\t" << KPDTAB[i].param << "\t"
           << KPDTAB[i].default_val << endl;
    f3.close();

    ofstream f4("MDT.txt");
    for (int i = 0; i < MDT.size(); i++)
        f4 << i << "\t" << MDT[i] << endl;
    f4.close();

    cout << "PASS-1 Complete. Files updated.\n";
    return 0;
}