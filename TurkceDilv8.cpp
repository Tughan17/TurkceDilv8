#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

// Değişken depolama birimleri
map<string, int> intDeg;
map<string, string> strDeg;
vector<string> kod;

// Metin temizleme fonksiyonu (Boşlukları temizler)
string trim(string s) {
    if (s.empty()) return s;
    size_t first = s.find_first_not_of(" \t\r\n");
    if (string::npos == first) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, (last - first + 1));
}

// Bir token'ın değerini döndürür (Değişken mi yoksa sayı mı?)
int getValue(string token) {
    token = trim(token);
    if (token.empty()) return 0;

    bool sayi = true;
    for (size_t i = 0; i < token.length(); i++) {
        if (!isdigit(token[i]) && !(i == 0 && token[i] == '-')) {
            sayi = false;
            break;
        }
    }

    if (sayi) return stoi(token);
    if (intDeg.count(token)) return intDeg[token];
    return 0;
}

// Matematiksel ifadeleri hesaplar (+, -, *, /)
int evalMath(string expr) {
    stringstream ss(expr);
    vector<int> values;
    vector<char> ops;
    string token;

    while (ss >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            ops.push_back(token[0]);
        }
        else {
            values.push_back(getValue(token));
        }
    }

    if (values.empty()) return 0;

    // Önce Çarpma ve Bölme işlemleri
    for (int i = 0; i < (int)ops.size(); ) {
        if (ops[i] == '*' || ops[i] == '/') {
            int a = values[i];
            int b = values[i + 1];
            int sonuc = (ops[i] == '*') ? (a * b) : (b != 0 ? a / b : 0);
            values[i] = sonuc;
            values.erase(values.begin() + i + 1);
            ops.erase(ops.begin() + i);
        }
        else {
            i++;
        }
    }

    // Sonra Toplama ve Çıkarma işlemleri
    int sonuc = values[0];
    for (int i = 0; i < (int)ops.size(); i++) {
        if (ops[i] == '+') sonuc += values[i + 1];
        if (ops[i] == '-') sonuc -= values[i + 1];
    }
    return sonuc;
}

// Mantıksal koşulları değerlendirir (==, !=, >, <, >=, <=, &&, ||)
bool evalCondition(string cond) {
    cond = trim(cond);
    if (cond.find("||") != string::npos) {
        size_t pos = cond.find("||");
        return evalCondition(cond.substr(0, pos)) || evalCondition(cond.substr(pos + 2));
    }
    if (cond.find("&&") != string::npos) {
        size_t pos = cond.find("&&");
        return evalCondition(cond.substr(0, pos)) && evalCondition(cond.substr(pos + 2));
    }

    stringstream ss(cond);
    string a, op, b;
    ss >> a >> op >> b;
    int v1 = getValue(a);
    int v2 = getValue(b);

    if (op == "==") return v1 == v2;
    if (op == "!=") return v1 != v2;
    if (op == ">")  return v1 > v2;
    if (op == "<")  return v1 < v2;
    if (op == ">=") return v1 >= v2;
    if (op == "<=") return v1 <= v2;
    return false;
}

// Atama işlemlerini (x = 5 veya isim = "Ahmet") merkezileştiren yardımcı fonksiyon
void islemUygula(string s) {
    s = trim(s);
    if (s.find('=') != string::npos && s.find("==") == string::npos) {
        size_t eq = s.find('=');
        string isim = trim(s.substr(0, eq));
        string sagTaraf = trim(s.substr(eq + 1));

        // Metin güncellemesi mi yoksa tamsayı ataması mı kontrolü
        if (strDeg.count(isim)) {
            if (sagTaraf.front() == '"' && sagTaraf.back() == '"')
                sagTaraf = sagTaraf.substr(1, sagTaraf.size() - 2);
            strDeg[isim] = sagTaraf;
        }
        else {
            intDeg[isim] = evalMath(sagTaraf);
        }
    }
}

// Blok bitişini (bitir) derinliğe göre bulan kritik fonksiyon
int bitisBul(int baslangic) {
    int derinlik = 1;
    int son = baslangic;
    while (son < (int)kod.size()) {
        string s = trim(kod[son]);
        // Yeni döngü blokları eklendi
        if (s.find("eger") == 0 || s.find("fdondur") == 0 || s.find("dongu") == 0 || s.find("dondur") == 0 || s == "yap") {
            derinlik++;
        }
        // yap döngüsünü kapatan "bitir dondur" veya normal "bitir"
        else if (s == "bitir" || s.find("bitir dondur") == 0) {
            derinlik--;
            if (derinlik == 0) return son;
        }
        else if (s == "degilse" && derinlik == 1) {
            return son; // eger bloğunun sonu degilse olabilir
        }
        son++;
    }
    return (int)kod.size() - 1;
}

// Komutları satır satır çalıştıran ana motor
void calistirBlok(int basla, int bitis) {
    for (int i = basla; i <= bitis; i++) {
        string s = trim(kod[i]);
        if (s.empty() || s.substr(0, 2) == "//") continue;

        // YAZDIR
        if (s.find("yazdir") == 0) {
            string expr = trim(s.substr(6));
            if (expr.front() == '"' && expr.back() == '"') {
                cout << expr.substr(1, expr.size() - 2) << endl;
            }
            else if (strDeg.count(expr)) {
                cout << strDeg[expr] << endl;
            }
            else {
                cout << evalMath(expr) << endl;
            }
            cout.flush(); // GUI bağlantısı için flush önemli
        }
        // OKU (Girdi Alma)
        else if (s.find("oku") == 0) {
            string isim = trim(s.substr(3));
            int inputVal;
            if (cin >> inputVal) intDeg[isim] = inputVal;
        }
        // TAMSAYI TANIMLAMA
        else if (s.find("tamsayi") == 0) {
            string kalan = trim(s.substr(8));
            size_t eq = kalan.find('=');
            if (eq != string::npos) {
                string isim = trim(kalan.substr(0, eq));
                intDeg[isim] = evalMath(kalan.substr(eq + 1));
            }
        }
        // METİN TANIMLAMA
        else if (s.find("metin") == 0) {
            string kalan = trim(s.substr(5));
            size_t eq = kalan.find('=');
            if (eq != string::npos) {
                string isim = trim(kalan.substr(0, eq));
                string deger = trim(kalan.substr(eq + 1));
                if (deger.front() == '"' && deger.back() == '"')
                    deger = deger.substr(1, deger.size() - 2);
                strDeg[isim] = deger;
            }
        }
        // EGER (Koşul)
        else if (s.find("eger") == 0) {
            string cond = trim(s.substr(4));
            int bBas = i + 1;
            int bBitis = bitisBul(bBas);

            bool sart = evalCondition(cond);
            if (sart) {
                calistirBlok(bBas, bBitis - 1);
            }

            // Degilse kontrolü
            if (bBitis < (int)kod.size() && trim(kod[bBitis]) == "degilse") {
                int dBas = bBitis + 1;
                int dBitis = bitisBul(dBas);
                if (!sart) {
                    calistirBlok(dBas, dBitis - 1);
                }
                i = dBitis;
            }
            else {
                i = bBitis;
            }
        }
        // FDONDUR (For Döngüsü -> Noktalı virgül ile 3 parametre)
        else if (s.find("fdondur") == 0) {
            string args = trim(s.substr(7));
            vector<string> parts;
            stringstream ss(args);
            string part;
            while (getline(ss, part, ';')) {
                parts.push_back(trim(part));
            }

            if (parts.size() == 3) {
                int bBas = i + 1;
                int bBitis = bitisBul(bBas);

                islemUygula(parts[0]); // Başlangıç (Örn: i = 0)
                while (evalCondition(parts[1])) { // Koşul (Örn: i < 5)
                    calistirBlok(bBas, bBitis - 1);
                    islemUygula(parts[2]); // Artış (Örn: i = i + 1)
                }
                i = bBitis;
            }
        }
        // YAP - DONDUR (Do-While Döngüsü)
        else if (s == "yap") {
            int bBas = i + 1;
            int bBitis = bitisBul(bBas);

            string bitisSatiri = trim(kod[bBitis]);
            string cond = "1 == 1"; // Herhangi bir koşul yazılmazsa (hata durumu)

            // Bitiş satırından koşulu ayıkla
            if (bitisSatiri.find("bitir dondur") == 0) {
                cond = trim(bitisSatiri.substr(12));
            }

            do {
                calistirBlok(bBas, bBitis - 1);
            } while (evalCondition(cond));

            i = bBitis;
        }
        // DONGU veya DONDUR (Standart While Döngüsü)
        else if (s.find("dongu") == 0 || s.find("dondur") == 0) {
            string cond = (s.find("dongu") == 0) ? trim(s.substr(5)) : trim(s.substr(6));
            int bBas = i + 1;
            int bBitis = bitisBul(bBas);

            while (evalCondition(cond)) {
                calistirBlok(bBas, bBitis - 1);
            }
            i = bBitis;
        }
        // DEĞER ATAMA (Genel kullanım)
        else if (s.find('=') != string::npos && s.find("==") == string::npos) {
            islemUygula(s);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "HATA: Dosya belirtilmedi!" << endl;
        return 1;
    }

    ifstream dosya(argv[1]);
    if (!dosya.is_open()) {
        cout << "HATA: Kod dosyasi acilamadi!" << endl;
        return 1;
    }

    string satir;
    while (getline(dosya, satir)) {
        string t = trim(satir);
        if (t == "calistir") break;
        if (!t.empty()) kod.push_back(satir);
    }
    dosya.close();

    if (!kod.empty()) {
        calistirBlok(0, (int)kod.size() - 1);
    }

    return 0;
}