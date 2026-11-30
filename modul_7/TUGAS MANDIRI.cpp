#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <cmath>
#include <cstdlib>
using namespace std;

// Konstanta (bukan data sensor, jadi boleh global)
const int MAX_SENSOR = 8;      // jumlah sensor maksimum
const int JAM = 6;             // pembacaan per sensor (jam 1-6)
const double SUHU_MIN = -10.0; // batas bawah suhu (Celsius)
const double SUHU_MAX = 60.0;  // batas atas suhu (Celsius)
const double EPS = 1e-9;       // toleransi perbandingan double

// ---------------------------------------------------------------
// Input tervalidasi
// ---------------------------------------------------------------

// Kontrak:
// Pre : lo <= hi.
// Post: mengembalikan bilangan bulat v dengan lo <= v <= hi.
//       Input bukan angka / di luar rentang ditolak dan diulang.
//       Jika input berakhir (EOF), program berhenti dengan rapi.
int bacaInt(const string& prompt, int lo, int hi) {
    int v;

    while (true) {
        cout << prompt;

        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (v >= lo && v <= hi)
                return v;

            cout << "  [!] Nilai harus " << lo
                 << " sampai " << hi << ".\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput berakhir. Program selesai.\n";
                exit(0);
            }

            cout << "  [!] Input bukan angka.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Kontrak:
// Pre : lo <= hi.
// Post: mengembalikan bilangan desimal v dengan lo <= v <= hi.
//       Input bukan angka / di luar rentang ditolak dan diulang.
double bacaDouble(const string& prompt, double lo, double hi) {
    double v;

    while (true) {
        cout << prompt;

        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (v >= lo && v <= hi)
                return v;

            cout << "  [!] Nilai harus " << lo
                 << " sampai " << hi << ".\n";
        } else {
            if (cin.eof()) {
                cout << "\nInput berakhir. Program selesai.\n";
                exit(0);
            }

            cout << "  [!] Input bukan angka.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR.
// Post: data[0..n-1][0..JAM-1] terisi suhu valid [SUHU_MIN, SUHU_MAX].
void bacaData(double data[][JAM], int n) {
    for (int s = 0; s < n; s++) {
        for (int j = 0; j < JAM; j++) {
            string p = "Sensor " + to_string(s + 1) + ", jam " +
                       to_string(j + 1) + " (" +
                       to_string((int)SUHU_MIN) + ".." +
                       to_string((int)SUHU_MAX) + "): ";

            data[s][j] = bacaDouble(p, SUHU_MIN, SUHU_MAX);
        }
    }
}

// ---------------------------------------------------------------
// Tampilan & statistik
// ---------------------------------------------------------------

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data[0..n-1] sudah terisi.
// Post: matriks tercetak rapi; data tidak berubah.
void tampilMatriks(const double data[][JAM], int n) {
    cout << fixed << setprecision(2);

    cout << "\n" << setw(9) << "Sensor";

    for (int j = 0; j < JAM; j++)
        cout << setw(8) << ("J" + to_string(j + 1));

    cout << "\n" << string(9 + 8 * JAM, '-') << "\n";

    for (int s = 0; s < n; s++) {
        cout << setw(9) << (s + 1);

        for (int j = 0; j < JAM; j++)
            cout << setw(8) << data[s][j];

        cout << "\n";
    }
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data terisi.
// Post: mn[s], mx[s], rata[s] = min/maks/rata-rata sensor s;
//       rataAll = rata-rata seluruh n*JAM pembacaan.
void hitungStatistik(const double data[][JAM], int n,
                     double mn[], double mx[],
                     double rata[], double& rataAll) {
    double totalAll = 0.0;

    for (int s = 0; s < n; s++) {
        mn[s] = data[s][0];
        mx[s] = data[s][0];

        double total = 0.0;

        for (int j = 0; j < JAM; j++) {
            if (data[s][j] < mn[s])
                mn[s] = data[s][j];

            if (data[s][j] > mx[s])
                mx[s] = data[s][j];

            total += data[s][j];
        }

        rata[s] = total / JAM;
        totalAll += total;
    }

    rataAll = totalAll / (n * JAM);
}

// Kontrak:
// Pre : mn, mx, rata terisi untuk n sensor.
// Post: tabel statistik tercetak.
void tampilStatistik(const double mn[], const double mx[],
                     const double rata[], double rataAll, int n) {
    cout << fixed << setprecision(2);

    cout << "\n" << setw(9) << "Sensor"
         << setw(10) << "Min"
         << setw(10) << "Maks"
         << setw(10) << "Rata"
         << "\n" << string(39, '-') << "\n";

    for (int s = 0; s < n; s++) {
        cout << setw(9) << (s + 1)
             << setw(10) << mn[s]
             << setw(10) << mx[s]
             << setw(10) << rata[s] << "\n";
    }

    cout << "Rata-rata keseluruhan: "
         << rataAll << " C\n";
}

// ---------------------------------------------------------------
// Anomali, peringkat, pencarian
// ---------------------------------------------------------------

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data terisi.
// Post: flag[s][j] = true bila data[s][j] > ambang;
//       mengembalikan jumlah anomali.
int deteksiAnomali(const double data[][JAM], int n,
                   double ambang, bool flag[][JAM]) {
    int count = 0;

    for (int s = 0; s < n; s++) {
        for (int j = 0; j < JAM; j++) {
            flag[s][j] = data[s][j] > ambang;

            if (flag[s][j])
                count++;
        }
    }

    return count;
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data terisi.
// Post: daftar pembacaan anomali tercetak.
void tampilAnomali(const double data[][JAM],
                   int n, double ambang) {
    bool flag[MAX_SENSOR][JAM];

    int count = deteksiAnomali(data, n, ambang, flag);

    cout << fixed << setprecision(2);

    if (count == 0) {
        cout << "Tidak ada pembacaan di atas "
             << ambang << " C.\n";
        return;
    }

    cout << count << " anomali (> "
         << ambang << " C):\n";

    for (int s = 0; s < n; s++) {
        for (int j = 0; j < JAM; j++) {
            if (flag[s][j]) {
                cout << "  Sensor " << (s + 1)
                     << ", jam " << (j + 1)
                     << ": " << data[s][j] << " C\n";
            }
        }
    }
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; rata[0..n-1] terisi.
// Post: idx berisi indeks sensor berdasarkan rata-rata menurun.
//       rata tidak diubah. Insertion sort stabil.
void urutkanPeringkat(const double rata[], int n, int idx[]) {
    for (int i = 0; i < n; i++)
        idx[i] = i;

    for (int i = 1; i < n; i++) {
        int key = idx[i];
        int k = i - 1;

        while (k >= 0 && rata[idx[k]] < rata[key]) {
            idx[k + 1] = idx[k];
            k--;
        }

        idx[k + 1] = key;
    }
}

// Kontrak:
// Pre : idx hasil urutkanPeringkat; rata terisi; n >= 1.
// Post: peringkat tercetak dari rata-rata tertinggi.
void tampilPeringkat(const double rata[],
                     const int idx[], int n) {
    cout << fixed << setprecision(2)
         << "\nPeringkat (rata-rata menurun):\n";

    for (int r = 0; r < n; r++) {
        cout << "  #" << (r + 1)
             << "  Sensor " << (idx[r] + 1)
             << "  " << rata[idx[r]] << " C\n";
    }
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data terisi.
// Post: posS dan posJ menyimpan semua posisi pembacaan
//       yang nilainya sama dengan target (toleransi EPS).
int cariPembacaan(const double data[][JAM], int n,
                  double target, int posS[], int posJ[]) {
    int found = 0;

    for (int s = 0; s < n; s++) {
        for (int j = 0; j < JAM; j++) {
            if (fabs(data[s][j] - target) < EPS) {
                posS[found] = s;
                posJ[found] = j;
                found++;
            }
        }
    }

    return found;
}

// Kontrak:
// Pre : 1 <= n <= MAX_SENSOR; data terisi.
// Post: laporan lengkap tercetak.
void tampilLaporan(const double data[][JAM], int n) {
    double mn[MAX_SENSOR], mx[MAX_SENSOR];
    double rata[MAX_SENSOR], rataAll;

    int idx[MAX_SENSOR];

    cout << "\n===== LAPORAN LENGKAP =====";

    tampilMatriks(data, n);

    hitungStatistik(data, n, mn, mx, rata, rataAll);

    tampilStatistik(mn, mx, rata, rataAll, n);

    urutkanPeringkat(rata, n, idx);

    tampilPeringkat(rata, idx, n);
}

void tampilMenu() {
    cout << "\n=== DASBOR SENSOR SUHU ===\n"
         << "1. Input data\n"
         << "2. Tampilkan matriks\n"
         << "3. Statistik\n"
         << "4. Deteksi anomali\n"
         << "5. Peringkat sensor\n"
         << "6. Cari pembacaan\n"
         << "7. Laporan lengkap\n"
         << "0. Keluar\n";
}

// main() hanya orkestrasi
int main() {
    double data[MAX_SENSOR][JAM] = {};

    int n = 0;
    bool terisi = false;

    while (true) {
        tampilMenu();

        int pilih = bacaInt("Pilihan (0-7): ", 0, 7);

        if (pilih == 0) {
            cout << "Terima kasih.\n";
            break;
        }

        if (pilih == 1) {
            n = bacaInt(
                "Jumlah sensor (1-8): ",
                1, MAX_SENSOR
            );

            bacaData(data, n);
            terisi = true;
            continue;
        }

        if (!terisi) {
            cout << "  [!] Data belum diinput. "
                 << "Pilih menu 1 dahulu.\n";
            continue;
        }

        double mn[MAX_SENSOR], mx[MAX_SENSOR];
        double rata[MAX_SENSOR], rataAll;

        int idx[MAX_SENSOR];

        switch (pilih) {
            case 2:
                tampilMatriks(data, n);
                break;

            case 3:
                hitungStatistik(data, n, mn, mx, rata, rataAll);
                tampilStatistik(mn, mx, rata, rataAll, n);
                break;

            case 4: {
                double ambang = bacaDouble(
                    "Ambang suhu: ", SUHU_MIN, SUHU_MAX
                );

                tampilAnomali(data, n, ambang);
                break;
            }

            case 5:
                hitungStatistik(data, n, mn, mx, rata, rataAll);
                urutkanPeringkat(rata, n, idx);
                tampilPeringkat(rata, idx, n);
                break;

            case 6: {
                double target = bacaDouble(
                    "Nilai dicari: ", SUHU_MIN, SUHU_MAX
                );

                int posS[MAX_SENSOR * JAM];
                int posJ[MAX_SENSOR * JAM];

                int f = cariPembacaan(
                    data, n, target, posS, posJ
                );

                cout << fixed << setprecision(2);

                if (f == 0) {
                    cout << "Nilai " << target
                         << " tidak ditemukan.\n";
                }

                for (int k = 0; k < f; k++) {
                    cout << "  Ditemukan: sensor "
                         << (posS[k] + 1)
                         << ", jam " << (posJ[k] + 1)
                         << "\n";
                }

                break;
            }

            case 7:
                tampilLaporan(data, n);
                break;
        }
    }

    return 0;
}