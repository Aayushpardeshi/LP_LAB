#include <iostream>      // For input/output (cout, cin)
#include <fstream>       // For file handling (ifstream, ofstream)
#include <sstream>       // For stringstream (parsing lines)
#include <string>        // For std::string
#include <unordered_map> // For symbol/literal tables (key-value storage)
#include <vector> 
using namespace std;

// ---------------- STRUCTURES ----------------
struct OPTAB {
    string opcode, mclass, mcode;
};
struct SYMTAB {
    int sno;
    string name, addr;
};
struct LITTAB {
    int lno;
    string name, addr;
};
struct POOLTAB {
    int no;
    string pno;  
};

// ---------------- GLOBAL TABLES ----------------
OPTAB op[] = {
    {"STOP","IS","00"},{"ADD","IS","01"},{"SUB","IS","02"},{"MUL","IS","03"},
    {"MOVER","IS","04"},{"MOVEM","IS","05"},{"COMP","IS","06"},{"BC","IS","07"},
    {"DIV","IS","08"},{"READ","IS","09"},{"PRINT","IS","10"},
    {"START","AD","01"},{"END","AD","02"},{"ORIGIN","AD","03"},
    {"EQU","AD","04"},{"LTORG","AD","05"},{"DC","DL","01"},{"DS","DL","02"}
};

vector<SYMTAB> ST;
vector<LITTAB> LT;
vector<POOLTAB> PT;

int LC = 0, pool_start = 0;

// ---------------- HELPER FUNCTIONS ----------------
int getOpcodeIndex(string code) {
    for (int i = 0; i < 18; i++)
        if (op[i].opcode == code) return i;
    return -1;
}

int getReg(string r) {
    if (r == "AREG") return 1;
    if (r == "BREG") return 2;
    if (r == "CREG") return 3;
    if (r == "DREG") return 4;
    return -1;
}

int getCond(string c) {
    if (c == "LT") return 1;
    if (c == "LE") return 2;
    if (c == "EQ") return 3;
    if (c == "GT") return 4;
    if (c == "GE") return 5;
    if (c == "ANY") return 6;
    return -1;
}

int findSym(string s) {
    for (int i = 0; i < ST.size(); i++)
        if (ST[i].name == s) return i;
    return -1;
}

int findLit(string s) {
    for (int i = 0; i < LT.size(); i++)
        if (LT[i].name == s) return i;
    return -1;
}

bool isNum(string s) {
    for (char c : s)
        if (!isdigit(c)) return false;
    return true;
}

vector<string> tokenize(string line) {
    vector<string> v;
    string w;
    stringstream ss(line);
    while (ss >> w) {
        if (w.back() == ',') w.pop_back();
        v.push_back(w);
    }
    return v;
}

// ---------------- FLUSH LITERALS ----------------
void flushLiterals(ofstream &ic) {
    if (pool_start < LT.size())
        PT.push_back({(int)PT.size() + 1, "#" + to_string(pool_start + 1)});

    for(int i = pool_start; i < LT.size(); i++) {
        LT[i].addr = to_string(LC);
        string val = LT[i].name.substr(2, LT[i].name.size() - 3); // ='5'
        ic << LC << " (DL,01)(C," << val << ")\n";
        LC++;
    }
    pool_start = LT.size();
}

// ---------------- MAIN ----------------
int main() {
    ifstream fin("input.txt");
    ofstream ic("intermediate.txt"), sym("symtab.txt"), lit("littab.txt"), pool("pooltab.txt");

    if (!fin) {
        cout << "Input file not found!\n";
        return 0;
    }

    string line;
    while (getline(fin,line)) 
    {
        if (line.empty()) continue;
        vector<string> t = tokenize(line);
        string label = "", opcode = "", op1 = "", op2 = "";

        if (getOpcodeIndex(t[0]) != -1) {
            opcode = t[0];
            if (t.size() > 1) op1 = t[1];
            if (t.size() > 2) op2 = t[2];
        } else {
            label = t[0];
            opcode = t[1];
            if (t.size() > 2) op1 = t[2];
            if (t.size() > 3) op2 = t[3];
            if (findSym(label) == -1)
                ST.push_back({(int)ST.size() + 1, label, to_string(LC)});
            else
                ST[findSym(label)].addr = to_string(LC);
        }

        int id = getOpcodeIndex(opcode);
        if (id == -1) continue;
        string icline = "(" + op[id].mclass + "," + op[id].mcode + ")";

        // ---------- START ----------
        if (opcode == "START") {
            if (isNum(op1)) LC = stoi(op1);
            icline += "(C," + op1 + ")";
            ic << icline << "\n";
            continue;
        }

        // ---------- ORIGIN ----------
        if (opcode == "ORIGIN") {
            string symb = op1, off = "0";
            int pos = symb.find_first_of("+-");
            char opch = '+';
            if (pos != string::npos) {
                opch = symb[pos];
                off = symb.substr(pos + 1);
                symb = symb.substr(0, pos);
            }
            int base = stoi(ST[findSym(symb)].addr);
            LC = (opch == '+') ? base + stoi(off) : base - stoi(off);
            ic << icline << "(S," << findSym(symb) + 1 << ")" << opch << off << "\n";
            continue;
        }

        // ---------- EQU ----------
        if (opcode == "EQU") {
            string val = ST[findSym(op1)].addr;
            ST[findSym(label)].addr = val;
            ic << icline << "(S," << findSym(op1) + 1 << ")\n";
            continue;
        }

        // ---------- LTORG / END ----------
        if (opcode == "LTORG" || opcode == "END") {
            ic << icline << "\n";
            flushLiterals(ic);
            if (opcode == "END") break;
            else continue;
        }

        string lcstr = to_string(LC);

        // ---------- DS / DC ----------
        if (opcode == "DS") {
            icline += "(C," + op1 + ")";
            LC += stoi(op1);
        } else if (opcode == "DC") {
            string val = op1.substr(1, op1.size() - 2);
            icline += "(C," + val + ")";
            LC++;
        }

        // ---------- Imperative Statements ----------
        else if (op[id].mclass == "IS") 
        {
            if (opcode == "BC") {
                icline += "(C," + to_string(getCond(op1)) + ")";
            } else if (opcode == "READ" || opcode == "PRINT") {
                if (findSym(op1) == -1)
                    ST.push_back({(int)ST.size() + 1, op1, "0"});
                icline += "(S," + to_string(findSym(op1) + 1) + ")";
            } else {
                int r = getReg(op1);
                icline += "(R," + to_string(r) + ")";
                if (!op2.empty()) {
                    if (op2[0] == '=') {
                        if (findLit(op2) == -1)
                            LT.push_back({(int)LT.size() + 1, op2, "0"});
                        icline += "(L," + to_string(findLit(op2) + 1) + ")";
                    } else if (isNum(op2)) {
                        icline += "(C," + op2 + ")";
                    } else {
                        if (findSym(op2) == -1)
                            ST.push_back({(int)ST.size() + 1, op2, "0"});
                        icline += "(S," + to_string(findSym(op2) + 1) + ")";
                    }
                }
            }
            LC++;
        }

        ic << lcstr << " " << icline << "\n";
    }

    // ---------- FINAL FLUSH ----------
    if (pool_start < LT.size()) flushLiterals(ic);

    // ---------- WRITE TABLES ----------
    for (auto &s : ST) sym << s.sno << " " << s.name << " " << s.addr << "\n";
    for (auto &l : LT) lit << l.lno << " " << l.name << " " << l.addr << "\n";
    for (auto &p : PT) pool << p.no << " " << p.pno << "\n";

    cout << "✅ Pass-1 completed successfully!\n";
    return 0;
}
