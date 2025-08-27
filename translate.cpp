#include <bits/stdc++.h>
using namespace std;

vector<string> letters = {
    "A","B","C","D","E","F","G","H","I","J","K","L","M","N",
    "\xC3\x91","O","P","Q","R","S","T","U","V","W","X","Y","Z"
};

static inline string trim(const string &s){
    size_t i=0,j=s.size();
    while(i<j && isspace((unsigned char)s[i])) ++i;
    while(j>i && isspace((unsigned char)s[j-1])) --j;
    return s.substr(i,j-i);
}

vector<string> split_whitespace(const string &s){
    vector<string> out;
    string token;
    for(size_t i=0;i<s.size();++i){
        unsigned char c = s[i];
        if(isspace(c)){
            if(!token.empty()){ out.push_back(token); token.clear(); }
        } else {
            token.push_back(s[i]);
        }
    }
    if(!token.empty()) out.push_back(token);
    return out;
}

string code_to_quipu(const string &code){
    string out;
    for(size_t i=0;i<code.size();++i){
        char c = code[i];
        if(!isdigit((unsigned char)c)) continue;
        int d = c - '0';
        int len = d + 1;
        if(!out.empty()) out.push_back(' ');
        out.append(string(len,'0'));
    }
    return out;
}

string quipu_to_code(const string &quipu){
    vector<string> parts = split_whitespace(quipu);
    string out;
    for(size_t i=0;i<parts.size();++i){
        const string &p = parts[i];
        if(p.empty()) continue;
        for(char ch: p) if(ch!='0') return string("ERROR: invalid quipu token");
        int digit = (int)p.size() - 1;
        out.push_back(char('0' + digit));
    }
    return out;
}

string dec_to_ternary3(int v){
    string s(3,'0');
    for(int i=2;i>=0;--i){ s[i] = char('0' + (v % 3)); v /= 3; }
    return s;
}

int ternary3_to_dec(const string &t){
    if(t.size()!=3) return -1;
    int v=0;
    for(char c: t){ if(c<'0' || c>'2') return -1; v = v*3 + (c - '0'); }
    return v;
}

vector<string> utf8_codepoints(const string &s){
    vector<string> out;
    for(size_t i=0;i<s.size();){
        unsigned char c = s[i];
        size_t len = 1;
        if((c & 0x80) == 0) len = 1;
        else if((c & 0xE0) == 0xC0) len = 2;
        else if((c & 0xF0) == 0xE0) len = 3;
        else if((c & 0xF8) == 0xF0) len = 4;
        else len = 1;
        if(i + len <= s.size()) out.push_back(s.substr(i,len));
        else out.push_back(s.substr(i));
        i += len;
    }
    return out;
}

string normalize_upper_with_ntilde(const string &s){
    string t = s;
    for(size_t i=0;i+1<t.size();++i){
        unsigned char a = t[i]; unsigned char b = t[i+1];
        if(a==0xC3 && b==0xB1){ t[i] = char(0xC3); t[i+1] = char(0x91); }
    }
    for(size_t i=0;i<t.size();++i){ unsigned char c = t[i]; if(c<128) t[i] = toupper(c); }
    return t;
}

string name_to_quipu(const string &name_raw){
    string name = normalize_upper_with_ntilde(trim(name_raw));
    vector<string> cps = utf8_codepoints(name);
    string out;
    for(size_t i=0;i<cps.size();++i){
        string cp = cps[i];
        if(cp.size()==1 && isspace((unsigned char)cp[0])){ if(!out.empty()) out.push_back(' '); out.append("0"); continue; }
        if(cp == "0"){
            if(!out.empty()) out.push_back(' ');
            out.append("0");
            continue;
        }
        int idx = -1;
        for(size_t j=0;j<letters.size();++j) if(letters[j] == cp) { idx = (int)j; break; }
        if(idx < 0) return string("ERROR: invalid letter: ") + cp;
        string t = dec_to_ternary3(idx);
        if(!out.empty()) out.push_back(' ');
        out.append(t);
    }
    return out;
}

string quipu_to_name(const string &quipu){
    vector<string> parts = split_whitespace(quipu);
    string out;
    for(size_t i=0;i<parts.size();++i){
        const string &p = parts[i];
        if(p.empty()) continue;
        if(p == "0") { out.push_back(' '); continue; }
        int v = ternary3_to_dec(p);
        if(v < 0 || v >= (int)letters.size()) return string("ERROR: invalid ternary token");
        out.append(letters[v]);
    }
    return out;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    while(true){
        cout << "--- Quipu Translator ---\n";
        cout << "1) code_to_quipu\n";
        cout << "2) quipu_to_code\n";
        cout << "3) name_to_quipu\n";
        cout << "4) quipu_to_name\n";
        cout << "5) order_to_quipu\n";
        cout << "6) quipu_to_order\n";
        cout << "7) exit\n";
        cout << "select option: " << flush;
        string option_line;
        if(!getline(cin, option_line)) break;
        int option = 0;
        try{ option = stoi(trim(option_line)); } catch(...) { option = 0; }
        if(option == 7) break;
        cout << "enter input: " << flush;
        string input;
        if(!getline(cin,input)) break;
        string result;
        switch(option){
            case 1: result = code_to_quipu(trim(input)); break;
            case 2: result = quipu_to_code(trim(input)); break;
            case 3: result = name_to_quipu(input); break;
            case 4: result = quipu_to_name(trim(input)); break;
            case 5: result = code_to_quipu(trim(input)); break;
            case 6: result = quipu_to_code(trim(input)); break;
            default: result = "ERROR: invalid option"; break;
        }
        cout << "result: " << result << "\n\n";
    }
    return 0;
}
