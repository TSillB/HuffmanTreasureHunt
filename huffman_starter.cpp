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
        if (s[0] == '#'){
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
        if (s[0] == '#'){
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

    int number;
    char letter;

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

struct HTNode{
    int val = -1, size = 0;
    HTNode* left = nullptr;
    HTNode* right = nullptr;

    HTNode (int val, int size){
        this->val = val;
        this->size = size;
    }

    HTNode (int val, int size, HTNode* left, HTNode* right){
        this->val = val;
        this->size = size;
        this->left = left;
        this->right = right;
    }
};

void dfs (HTNode* node, map<int, string> &codes, string &s){
    if (node->left == nullptr)
        codes[node->val] = s;
    else {
        s += '0';
        dfs(node->left, codes, s);
        s.pop_back();
        s += '1';
        dfs(node->right, codes, s);
        s.pop_back();
    }
}

string solveStep5() {
    string s = partsOf("s5_freq.txt")[0];
    istringstream ss(s);

    auto cmp = [](HTNode* a, HTNode* b){
        return a->size < b->size || (a->size == b->size && a->val < b->val);
    };

    multiset<HTNode*, decltype(cmp)> sv(cmp);
    while ((ss >> ws).peek() != istringstream::traits_type::eof()){
        int asciint, freq;
        ss >> asciint >> freq;
        sv.insert(new HTNode(asciint, freq));
    }

    int id = 1000;
    while (sv.size() > 1){
        HTNode* l = *sv.begin(); sv.erase(sv.begin());
        HTNode* r = *sv.begin(); sv.erase(sv.begin());
        sv.insert(new HTNode(id++, l->size+r->size, l, r));
    }

    HTNode* root = *sv.begin();
    map<int, string> codes; s = "";
    dfs(root, codes, s);

    s = "";
    for (auto &[k, v]:codes)
        s += v;
    return s;
}

void dfs2 (HTNode* node, map<string, char> &codes, string &s){
    if (node->left == nullptr)
        codes[s] = *new char(node->val);
    else {
        s += '0';
        dfs2(node->left, codes, s);
        s.pop_back();
        s += '1';
        dfs2(node->right, codes, s);
        s.pop_back();
    }
}

string solveStep6()  {
    vector<string> parts = partsOf("clue2/clue2_frequency_scroll.txt");
    parts[1] = onlyBits(parts[1]);
    istringstream ss(parts[0]);

    auto cmp = [](HTNode* a, HTNode* b) -> bool {
        return a->size < b->size || (a->size == b->size && a->val < b->val);
    };

    multiset<HTNode*, decltype(cmp)> sv(cmp);
    while ((ss >> ws).peek() != istringstream::traits_type::eof()){
        int asciint, freq;
        ss >> asciint >> freq;
        sv.insert(new HTNode(asciint, freq));
    }

    int id = 1000;
    while (sv.size() > 1){
        HTNode* l = *sv.begin(); 
        sv.erase(sv.begin());
        HTNode* r = *sv.begin(); 
        sv.erase(sv.begin());
        sv.insert(new HTNode(id++, l->size+r->size, l, r));
    }

    HTNode* root = *sv.begin();
    map<string, char> codes; string s = "";
    dfs2(root, codes, s);

    string out = "", inter = "";
    for (char c:parts[1]){
        inter += c;
        if (codes.find(inter) != codes.end())
            out += codes[inter], inter = "";
    }
    return out;
}

string solveStep7()  { /* s7_freq.txt            */ return ""; }
string solveStep8()  {
    vector<string> parts = partsOf("clue3/clue3_tree_map.txt");
    parts[0] = onlyBits(parts[0]), parts[2] = onlyBits(parts[2]);\

    vector<HTNode*> tree_stack = {new HTNode(-1, -1)}; HTNode* root;
    for (int i = 1; i < parts[0].size();){
        char c = parts[0][i];
        HTNode* temp;
        if (c == '0')
            temp = new HTNode(-1, -1), i++;
        else
            temp = new HTNode(stoi(parts[0].substr(i+1, 8), nullptr, 2), -1), i += 9;

        while (tree_stack.size() && tree_stack.back()->right != nullptr)
            root = tree_stack.back(), tree_stack.pop_back();

        if (tree_stack.back()->left == nullptr)
            tree_stack.back()->left = temp;
        else
            tree_stack.back()->right = temp;
            
        if (temp->val == -1)
            tree_stack.push_back(temp);
    }
    while (tree_stack.size() && tree_stack.back()->right != nullptr)
        root = tree_stack.back(), tree_stack.pop_back();

    map<string, char> codes; string s = "";
    dfs2(root, codes, s);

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
//     solveStep8();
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
