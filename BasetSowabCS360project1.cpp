// Baset Sowab CS 360 Project 1
// Frequency Analysis
#include <iostream>
#include <string>
#include <array>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cctype>
using namespace std;

void showFrequencyAnalysis(const string& cipher) {
    cout << "\n=== FREQUENCY ANALYSIS ===\n\n";
    
    // English frequencies from Table 1.1
    array<double, 26> englishFreq = {
        0.0817, 0.0150, 0.0278, 0.0425, 0.1270, 0.0223, 0.0202, 0.0609,
        0.0697, 0.0015, 0.0077, 0.0403, 0.0241, 0.0675, 0.0751, 0.0193,
        0.0010, 0.0599, 0.0633, 0.0906, 0.0276, 0.0098, 0.0236, 0.0015,
        0.0197, 0.0007
    };
    
    // Count letters in cipher
    array<int, 26> count{};
    int total = 0;
    
    for (char c : cipher) {
        if (c >= 'a' && c <= 'z') {
            count[c - 'a']++;
            total++;
        }
    }
    
    // Calculate cipher frequencies
    vector<pair<double, char>> cipherFreq;
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            double freq = (double)count[i] / total;
            cipherFreq.push_back({freq, 'a' + i});
        }
    }
    
    // Sort by frequency (highest first)
    sort(cipherFreq.rbegin(), cipherFreq.rend());
    
    cout << "Total letters analyzed: " << total << "\n\n";
    cout << "CIPHER TEXT FREQUENCIES vs ENGLISH FREQUENCIES\n";
    cout << "Letter  Count   Cipher%   English%   Difference\n";
    cout << "----------------------------------------------\n";
    
    for (const auto& pair : cipherFreq) {
        char letter = pair.second;
        int letterCount = count[letter - 'a'];
        double cipherPercent = pair.first * 100;
        double englishPercent = englishFreq[letter - 'a'] * 100;
        double diff = cipherPercent - englishPercent;
        
        cout << "  " << (char)toupper(letter) << "      " << setw(3) << letterCount 
             << "      " << fixed << setprecision(2) << setw(5) << cipherPercent << "%"
             << "      " << setw(5) << englishPercent << "%"
             << "      " << showpos << setw(6) << diff << "%" << noshowpos << "\n";
    }
    
    cout << "\nMost frequent cipher letters: ";
    for (int i = 0; i < min(5, (int)cipherFreq.size()); i++) {
        cout << (char)toupper(cipherFreq[i].second) << " ";
    }
    cout << "\nMost frequent English letters: E T A O I N\n";
}

int main() {
    string cipher = R"(lrvmnir bpr sumvbwvr jx bpr lmiwv yjeryrkbi jx qmbm wi
bpr xjvni mkd ymibrut jx irhx wi bpr riirkvr jx
ymbinlmtmipw utn qmumbr dj w ipmhh but bj rhnvwdmbr bpr
yjeryrkbi jx bpr qmbm mvvjudwko bj yt wkbrusurbmbwjk
lmird jk xjubt trmui jx ibndt
wb wi kjb mk rmit bmiq bj rashmwk rmvp yjeryrkb mkd wbi
iwokwxwvmkvr mkd ijyr ynib urywmk nkrashmwkrd bj ower m
vjyshrbr rashmkmbwjk jkr cjnhd pmer bj lr fnmhwxwrd mkd
wkiswurd bj invp mk rabrkb bpmb pr vjnhd urmvp bpr ibmbr
jx rkhwopbrkrd ywkd vmsmlhr jx urvjokwgwko ijnkdhrii
ijnkd mkd ipmsrhrii ipmsr w dj kjb drry ytirhx bpr xwkmh
mnbpjuwbt lnb yt rasruwrkvr cwbp qmbm pmi hrxb kj djnlb
bpmb bpr xjhhjcwko wi bpr sujsru msshwvmbwjk mkd
wkbrusurbmbwjk w jxxru yt bprjuwri wk bpr pjsr bpmb bpr
riirkvr jx jqwkmcmk qmumbr cwhh urymwk wkbmvb)";

    // Cipher the text to English
    string result = "";
    for (char c : cipher) {
        switch(c) {
            case 'l': result += 'b'; break;
            case 'r': result += 'e'; break;
            case 'v': result += 'c'; break;
            case 'm': result += 'a'; break;
            case 'n': result += 'u'; break;
            case 'i': result += 's'; break;
            case 'b': result += 't'; break;
            case 'p': result += 'h'; break;
            case 's': result += 'p'; break;
            case 'u': result += 'r'; break;
            case 'w': result += 'i'; break;
            case 'j': result += 'o'; break;
            case 'x': result += 'f'; break;
            case 'q': result += 'k'; break;
            case 't': result += 'y'; break;
            case 'k': result += 'n'; break;
            case 'd': result += 'd'; break;
            case 'y': result += 'm'; break;
            case 'e': result += 'v'; break;
            case 'o': result += 'g'; break;
            case 'f': result += 'q'; break;
            case 'a': result += 'x'; break;
            case 'h': result += 'l'; break;
            case 'c': result += 'w'; break;
            case 'g': result += 'z'; break;
            case 'z': result += 'j'; break;
            default: result += c; break;
        }
    }
    
    // Show frequency analysis first
    showFrequencyAnalysis(cipher);
    
    // Then show the decoded text
    cout << "\n=== DECODED TEXT ===\n\n";
    cout << result << endl;
    return 0;
}