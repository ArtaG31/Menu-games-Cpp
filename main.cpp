#include <iostream>
#include <ctime>
#include <algorithm>
#include <string>
#include <vector>
#include <fstream>    
#include <random>     
#include <chrono>     
#include <thread>    
using namespace std;
 



void displayWord(const string& word, const vector<bool>& guessed) {
    for (size_t i = 0; i < word.size(); ++i) {
        if (guessed[i])
            cout << word[i] << " ";
        else
            cout << "_ ";
    }
    cout << endl;
}


bool isWordGuessed(const vector<bool>& guessed) {
    return all_of(guessed.begin(), guessed.end(), [](bool b) { return b; });
}




static string to_lower_copy(const string &s) {
    string r = s;
    for (char &c : r) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    return r;
}

vector<string> load_words(const string &filename) {
    vector<string> words;
    ifstream f(filename);
    if (f.is_open()) {
        string line;
        while (getline(f, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back(); // windows CR
            if (!line.empty()) words.push_back(line);
        }
    }
    return words;
}

string shuffle_word(const string &w, mt19937 &rng) {
    string s = w;
    if (s.size() <= 1) return s;
    for (int attempt = 0; attempt < 50; ++attempt) {
        shuffle(s.begin(), s.end(), rng);
        if (s != w) return s;
    }
    return s;
}

int main() {
    string nama, nim, jawaban;
 
    cout << "masukan nama :";
    getline(cin, nama);
 
    transform(nama.begin(), nama.end(), nama.begin(), ::toupper);
 
    cout << "masukan nim :";
    cin >> nim;
    cin.ignore();
    cout << "nama kamu " << nama << " nim kamu " << nim << endl;
 
    // loading display removed
 
    srand(time(0));
 
    cout << "ingin bermain ? (y/n) :";
    getline(cin, jawaban);
 
    do {
        if (jawaban == "y" || jawaban == "Y") {
            cout << "=========================" << endl;
            cout << "===SILAHKAN PILIH GAME===" << endl;
            cout << "=========================" << endl;
            cout << "1. tebak angka" << endl;
            cout << "2. suit" << endl;
            cout << "3. tebak kata (hangman)" << endl;
            cout << "4. tebak kata (Guess the Word)" << endl;
            cout << "5. EXIT" << endl;
            cout << "masukan pilihan kamu :";
            int pilihan;
            cin >> pilihan;
            cin.ignore();
            switch (pilihan) {
                case 1: {
                    // loading display removed
                    cout << "kamu memilih tebak angka" << endl;
 
                   
                    auto read_int = [](const string &prompt) -> int {
                        int x;
                        while (true) {
                            cout << prompt;
                            if (cin >> x) {
                              
                                cin.ignore(10000, '\n');
                                return x;
                            } else {
                                cout << "Input tidak valid. Masukkan angka bulat.\n";
                                cin.clear();
                                cin.ignore(10000, '\n');
                            }
                        }
                    };
 
                    
                    auto yes_no = [](const string &prompt) -> bool {
                        string s;
                        while (true) {
                            cout << prompt << " (y/n): ";
                            if (!(cin >> s)) {
                                cin.clear();
                                cin.ignore(10000, '\n');
                                continue;
                            }
                           
                            cin.ignore(10000, '\n');
                            if (s.empty()) continue;
                            char c = s[0];
                            if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
                            if (c == 'y') return true;
                            if (c == 'n') return false;
                            cout << "Jawab 'y' atau 'n'.\n";
                        }
                    };

                 
                   random_device rd;
                   mt19937 mt(rd());
 
                    cout << "=== GAME TEBAK ANGKA ===\n";
                    cout << "Aturan singkat: Tebak angka rahasia dalam rentang yang dipilih.\n\n";
 
                    do {
                        cout << "Pilih tingkat kesulitan:\n";
                        cout << "1) Mudah (1 - 10)\n";
                        cout << "2) Sedang (1 - 100)\n";
                        cout << "3) Sulit (1 - 1000)\n";
                        cout << "4) Kustom (masukkan rentang sendiri)\n";
 
                        int pilihanRange = read_int("Masukkan pilihan (1-4): ");
                        int low = 1, high = 100;
 
                        if (pilihanRange == 1) { low = 1; high = 10; }
                        else if (pilihanRange == 2) { low = 1; high = 100; }
                        else if (pilihanRange == 3) { low = 1; high = 1000; }
                        else if (pilihanRange == 4) {
                            int a = read_int("Masukkan batas bawah (integer): ");
                            int b = read_int("Masukkan batas atas  (integer): ");
                            if (a <= b) { low = a; high = b; }
                            else { low = b; high = a; }
                        } else {
                            cout << "Pilihan tidak dikenal, pakai default 1-100.\n";
                            low = 1; high = 100;
                        }
 
                        if (low == high) {
                            cout << "Rentang sama untuk rendah=tinggi, menambah 10 ke batas atas.\n";
                            high = low + 10;
                        } else if (high - low > 100000000) {
                            cout << "Rentang terlalu besar — dibatasi supaya wajar.\n";
                            high = low + 1000000;
                        }
 
                       uniform_int_distribution<int> dist(low, high);
                        int secret = dist(mt);
 
                        cout << "\nTebak angka antara " << low << " dan " << high << ".\n";
                        cout << "Ketik 0 kalau ingin menyerah dan mengakui bahwa\n";
                        cout << "kamu cupu dan ingin melihat jawaban karena kamu cupu\n";
 
                        int attempts = 0;
                        while (true) {
                            int guess = read_int("Tebakanmu: ");
                            attempts++;
                            if (guess == 0) {
                                cout << "Kamu menyerah karena kammu cupu. Angka sebenarnya: " << secret << "\n";
                                break;
                            }
                            if (guess < low || guess > high) {
                                cout << "Di luar rentang. Ingat rentang: " << low << " - " << high << ".\n";
                                continue;
                            }
                            if (guess == secret) {
                                cout << "Selamat! Tebakan tepat dalam " << attempts << " percobaan.\n";
                                if (attempts == 1) cout << "Wow — langsung benar sekali tebak!\n";
                                else if (attempts <= 5) cout << "Keren — cepat juga.\n";
                                else if (attempts <= 12) cout << "Bagus, terus latih feeling-mu.\n";
                                else cout << "Akhirnya berhasil — jangan patah semangat.\n";
                                break;
                            } else if (guess < secret) {
                                cout << "Terlalu kecil. Coba angka lebih besar.\n";
                            } else {
                                cout << "Terlalu besar. Coba angka lebih kecil.\n";
                            }
                        }
 
                    } while (yes_no("\nMau main lagi?"));
                    break;
                }
                case 2: {

                    // loading display removed
 
                    cout << "kamu memilih suit" << endl;
                    int komputer = rand() % 3 + 1;
                    int player;
                    cout << "=== Game Suit ===" << endl;
                    cout << "Pilih:\n1. Gunting\n2. Batu\n3. Kertas\nPilihan kamu: ";
                    cin >> player;
                    cin.ignore();
                    cout << "Komputer memilih: " << komputer << endl;
                    if (player == komputer) {
                        cout << "Seri!" << endl;
                    } else if ((player == 1 && komputer == 3) ||
                               (player == 2 && komputer == 1) ||
                               (player == 3 && komputer == 2)) {
                        cout << "Kamu HOKI!" << endl;
                    } else {
                        cout << "Kamu cupu!" << endl;
                    }
                    break;
                }
                case 3: {
                    // loading for case 3
                                        // loading display removed
 
                    cout << "Kamu memilih tebak kata (hangman)" << endl;
                    string word = "POLITEKNIK NEGERI INDRAMAYU";
                    vector<bool> guessed(word.size(), false);
                    vector<char> wrongGuesses;
                    int maxWrong = 6;
 
                    cout << "=== Hangman Game ===" << endl;
 
                    while (wrongGuesses.size() < maxWrong && !isWordGuessed(guessed)) {
                        displayWord(word, guessed);
                        cout << "Tebakan Salah (" << wrongGuesses.size() << "/" << maxWrong << "): ";
                        for (char c : wrongGuesses) cout << c << " ";
                        cout << endl;
 
                        cout << "Tebak huruf: ";
                        char guess;
                        cin >> guess;
                        guess = tolower(guess);
 
                        bool found = false;
                        for (size_t i = 0; i < word.size(); ++i) {
                            if (word[i] == guess && !guessed[i]) {
                                guessed[i] = true;
                                found = true;
                            }
                        }
 
                        if (!found) {
                            if (find(wrongGuesses.begin(), wrongGuesses.end(), guess) == wrongGuesses.end())
                                wrongGuesses.push_back(guess);
                            else
                                cout << "Kamu sudah menebak huruf itu!" << endl;
                        }
                    }
 
                    if (isWordGuessed(guessed)) {
                        cout << "Selamat! Kamu berhasil menebak kata: " << word << endl;
                    } else {
                        cout << "Kamu Kalah ! Katanya adalah: " << word << endl;
                    }
                    cin.ignore();
                    break;
                }
                case 4: {
                    // loading for case 4
                    // loading display removed
                    vector<string> words = load_words("KATA.txt");
                    if (words.empty()) {
                        words = {
                            "apel", "jeruk", "mangga", "pisang", "anggur",
                            "durian", "stroberi", "semangka", "nanas", "melon"
                        };
                    }
 
                    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
                    uniform_int_distribution<size_t> dist(0, words.size() - 1);
 
                    cout << "Guess the Word (tebak kata). Ketik 'quit' untuk keluar.\n\n";
 
                    while (true) {
                        const string original = words[dist(rng)];
                        const string scrambled = shuffle_word(original, rng);
 
                        cout << "Susunan huruf: " << scrambled << "\nTebakan: ";
                        string guess;
                        if (!getline(cin, guess)) break;
                        if (!guess.empty() && guess.back() == '\r') guess.pop_back();
 
                        string lg = to_lower_copy(guess);
                        if (lg == "quit") {
                            cout << "Keluar. Jawaban asli: " << original << "\n";
                            break;
                        }
 
                        if (to_lower_copy(original) == lg) {
                            cout << "Benar! Kata: " << original << "\n\n";
                        } else {
                            cout << "Salah. Jawaban: " << original << "\n\n";
                        }
 
                        cout << "Mau main lagi? (enter untuk lanjut, ketik 'n' untuk keluar) ";
                        string line;
                        if (!getline(cin, line)) break;
                        if (!line.empty() && to_lower_copy(line) == "n") {
                            cout << "Keluar.\n";
                            break;
                        }
                        cout << "\n";
                    }
                    break;
                }
                case 5:
                    cout << "=========================" << endl;
                    cout << "======TERIMA KASIH=======" << endl;
                    cout << "=========================" << endl;
                    return 0;
                default:
                    cout << "pilihan tidak tersedia" << endl;
            }
        } else if (jawaban == "n" || jawaban == "N") {
            cout << "=========================" << endl;
            cout << "======TERIMA KASIH=======" << endl;
            cout << "=========================" << endl;
            break;
        } else {
            cout << "kamu gabisa baca kah?" << endl;
            break;
        }
        cout << "=========================" << endl;
        cout << "APAKAH INGIN BERMAIN LAGI? (y/n) :";
        getline(cin, jawaban);
    } while (jawaban == "y" || jawaban == "Y");
 
    return 0;
}
