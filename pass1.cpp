#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
using namespace std;

// --- Same helper functions as before ---
string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
vector<string> splitComma(const string &s) {
    vector<string> res; stringstream ss(s); string token;
    while (getline(ss, token, ',')) res.push_back(trim(token));
    return res;
}

// --- Structures ---
struct MNTEntry { string name; int pp, kp, mdtp, kpdtp; };
struct KPDTABEntry { string param, defval; };

int main() {
    ifstream fin("macro_input.txt");
    if (!fin) { cout << "❌ File not found!\n"; return 0; }

    vector<MNTEntry> MNT;
    vector<KPDTABEntry> KPDTAB;
    vector<string> MDT;
    vector<vector<string>> PNTABs;

    int kpIndex = 1, mdtIndex = 1;
    string line;

    while (getline(fin, line)) {
        line = trim(line);
        if (line == "MACRO") {
            getline(fin, line); // macro header
            stringstream ss(line);
            string name; ss >> name;
            string rest; getline(ss, rest);
            vector<string> params = splitComma(trim(rest));

            vector<string> PNTAB;
            map<string, int> Pmap;
            int pp = 0, kp = 0, kpdtp = kpIndex;

            for (auto &p : params) {
                if (p.empty()) continue;
                size_t eq = p.find('=');
                string pname = trim(p.substr(0, eq));
                string def = (eq != string::npos) ? trim(p.substr(eq + 1)) : "";
                PNTAB.push_back(pname);
                Pmap[pname] = PNTAB.size();
                if (eq != string::npos) { KPDTAB.push_back({pname, def}); kp++; kpIndex++; }
                else pp++;
            }

            MNT.push_back({name, pp, kp, mdtIndex, kp ? kpdtp : 0});
            PNTABs.push_back(PNTAB);

            // --- Read macro body until MEND ---
            while (getline(fin, line)){
                line = trim(line);
                if (line == "MEND") { MDT.push_back("MEND"); mdtIndex++; break; }
                if (line.empty()) continue;

                stringstream bs(line);
                string op; bs >> op;
                string ops; getline(bs, ops);
                vector<string> args = splitComma(trim(ops));

                for (auto &x : args)
                    if (!x.empty() && x[0] == '&' && Pmap.count(x))
                        x = "(P," + to_string(Pmap[x]) + ")";

                string out = op;
                for (size_t i = 0; i < args.size(); i++)
                    out += "," + args[i];
                MDT.push_back(out);
                mdtIndex++;
            }
        }
    }

    // --- Write Output Files ---
    ofstream mnt("MNT.txt"), kpd("KPDTAB.txt"), mdt("MDT.txt"), pnt("PNTAB.txt");

    mnt << "Name\t#PP\t#KP\tMDTP\tKPDTP\n";
    for (auto &m : MNT)
        mnt << m.name << "\t" << m.pp << "\t" << m.kp << "\t" << m.mdtp << "\t" << (m.kp ? m.kpdtp : 0) << "\n";

    kpd << "Param\tDefault\n";
    for (auto &k : KPDTAB)
        kpd << k.param << "\t" << (k.defval.empty() ? "-" : k.defval) << "\n";

    for (size_t i = 0; i < PNTABs.size(); ++i) {
        pnt << "PNTAB for " << MNT[i].name << ":\n";
        for (size_t j = 0; j < PNTABs[i].size(); ++j)
            pnt << (j+1) << "\t" << PNTABs[i][j] << "\n";
        pnt << "\n";
    }

    for (size_t i = 0; i < MDT.size(); ++i)
        mdt << (i+1) << "\t" << MDT[i] << "\n";

    cout << "✅ Pass 1 complete. Files generated: MNT.txt, MDT.txt, KPDTAB.txt, PNTAB.txt\n";
    return 0;
}
