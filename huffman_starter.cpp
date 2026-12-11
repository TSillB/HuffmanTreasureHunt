// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define all(x) x.begin(), x.end()

const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

struct HTNode {
    int ascii = -1, freq = 0;
    HTNode* left = nullptr;
    HTNode* right = nullptr;

    HTNode (int ascii, int freq, HTNode* left = nullptr, HTNode* right = nullptr) 
    : ascii(ascii), freq(freq), left(left), right(right) {}
};

map<int, int> get_ascii_freq_map (string &freqMap){
    istringstream in(freqMap);
    map<int, int> freq_map;
    int asciint, freq;
    while (in >> asciint >> freq)
        freq_map[asciint] = freq;
    return freq_map;
}

HTNode* buildTree(const map<int, int>& freqMap) {
    auto cmp = [](HTNode* a, HTNode* b) {
        if (a->freq != b->freq) return a->freq > b->freq;
        return a->ascii > b->ascii;
    };
    priority_queue<HTNode*, vector<HTNode*>, decltype(cmp)> pq(cmp);

    for (auto& [ascii, freq] : freqMap) {
        pq.push(new HTNode(ascii, freq));
    }

    int id = 1000;
    while (pq.size() > 1) {
        HTNode* l = pq.top(); pq.pop();
        HTNode* r = pq.top(); pq.pop();
        pq.push(new HTNode(id++, l->freq + r->freq, l, r));
    }
    return pq.empty() ? nullptr : pq.top();
}

void unpack_tree_ascii_to_code (HTNode* node, map<int, string> &codes, string &s){
    if (node->left == nullptr)
        codes[node->ascii] = s;
    else {
        s += '0', unpack_tree_ascii_to_code(node->left, codes, s), s.pop_back();
        s += '1', unpack_tree_ascii_to_code(node->right, codes, s), s.pop_back();
    }
}

void unpack_tree_code_to_char (HTNode* node, map<string, char> &codes, string &s){
    if (node->left == nullptr)
        codes[s] = *new char(node->ascii);
    else {
        s += '0', unpack_tree_code_to_char(node->left, codes, s), s.pop_back();
        s += '1', unpack_tree_code_to_char(node->right, codes, s), s.pop_back();
    }
}

void serializeTree(HTNode* node, string& out) {
    if (!node) return;

    if (node->left == nullptr) {
        out += '1'+ bitset<8>(node->ascii).to_string();
        return;
    }

    out += '0';
    serializeTree(node->left, out);
    serializeTree(node->right, out);
}

HTNode* deserializeTree (string& tree, int &ptr){
    HTNode* node;
    if (tree[ptr] == '0')
        node = new HTNode(-1, -1), ptr++;
    else {
        node = new HTNode(stoi(tree.substr(ptr+1, 8), nullptr, 2), -1), ptr += 9;
        return node;
    }
    node->left = deserializeTree(tree, ptr);
    node->right = deserializeTree(tree, ptr);
    return node;
}

string solveStep1()  { 
    ifstream fin("s1_text.txt");
    string s; map<char, int> sm;
    
    while (getline(fin, s)){
        for (char c:s)
            sm[c]++;
    }

    vector<pair<int, char>> sv;
    for (auto &[k, v]:sm)
        sv.push_back({v, k});
    sort(all(sv), [](pair<int, char> &a, pair<int, char> &b){
        return a.first > b.first || (a.first == b.first && a.second < b.second);
    });

    string out = "";
    for (pair<int, char> x:sv)
        out += x.second;
    
    return out;
}

string solveStep2(){ 
    ifstream fin("s2_table.txt");
    string s;
    int part = 0;
    map<string, char> codes;

    while (getline(fin, s)){
        if (!s.empty() && s[0] == '#'){
            part++;
            continue;
        }
        if (part == 1){
            istringstream ss(s);
            int asciint; string bitstring;
            ss >> asciint >> bitstring;
            char ascii_char = asciint;
            codes[bitstring] = ascii_char;
        }
        if (part == 2)
            break;
    }

    string out = "", inter = "";
    for (char c:s){
        inter += c;
        if (codes.find(inter) != codes.end())
            out += codes[inter], inter = "";
    }
    return out;
}

string solveStep3()  { 
    ifstream fin("clue1_codebook.txt");
    string s, sss = "";
    int part = 0;
    map<string, char> codes;

    while (getline(fin, s)){
        if (!s.empty() && s[0] == '#'){
            part++;
            continue;
        }
        if (part == 2){
            istringstream ss(s);
            int asciint; string bitstring;
            ss >> asciint >> bitstring;
            char ascii_char = asciint;
            codes[bitstring] = ascii_char;
        }
        if (part == 3){
            sss += s;
        }
    }

    string out = "", inter = "";
    for (char c:sss){
        inter += c;
        if (codes.find(inter) != codes.end())
            out += codes[inter], inter = "";
    }
    return out;
}

string solveStep4() {
    string content = readFile("s4_queue.txt");
    stringstream ss(content);

    priority_queue<
        pair<int, char>,
        vector<pair<int, char>>,
        greater<pair<int, char>>
    > pq;

    string line;
    while (getline(ss, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        stringstream lineStream(line);
        int number;
        char letter;
        if (lineStream >> number >> letter) {
            pq.push({number, letter});
        }
    }

    string ans = "";
    while (!pq.empty()) {
        ans += pq.top().second;
        pq.pop();
    }

    return ans;
}

string solveStep5() {
    HTNode* root = buildTree(get_ascii_freq_map(partsOf("s5_freq.txt")[0]));
    map<int, string> codes; 
    string s = "";
    unpack_tree_ascii_to_code(root, codes, s);

    s = "";
    for (auto &[k, v]:codes)
        s += v;
    return s;
}

string solveStep6()  {
    vector<string> parts = partsOf("clue2/clue2_frequency_scroll.txt");
    parts[1] = onlyBits(parts[1]);

    HTNode* root = buildTree(get_ascii_freq_map(parts[0]));
    map<string, char> codes; string s = "";
    unpack_tree_code_to_char(root, codes, s);

    string out = "", inter = "";
    for (char c:parts[1]){
        inter += c;
        if (codes.find(inter) != codes.end())
            out += codes[inter], inter = "";
    }
    return out;
}

string solveStep7() {
    vector<string> parts = partsOf("s7_freq.txt");
    istringstream in(parts[0]);
    map<int, int> freqMap;
    int asciint, freq;
    while (in >> asciint >> freq) {
        freqMap[asciint] = freq;
    }

    HTNode* root = buildTree(freqMap);
    string out = "";
    serializeTree(root, out);
    return out;
}

string solveStep8()  {
    vector<string> parts = partsOf("clue3/clue3_tree_map.txt");
    parts[0] = onlyBits(parts[0]), parts[2] = onlyBits(parts[2]);

    int ptr = 0;
    HTNode* root = deserializeTree(parts[0], ptr);
    map<string, char> codes; string s = "";
    unpack_tree_code_to_char(root, codes, s);

    string out = "", inter = "";
    for (char c:parts[2]){
        inter += c;
        if (codes.find(inter) != codes.end())
            out += codes[inter], inter = "";
    }
    return out;
}
string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// int main(){
//     solveStep6();
// }

int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}