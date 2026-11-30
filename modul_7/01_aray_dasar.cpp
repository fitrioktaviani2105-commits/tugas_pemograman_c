#include <iostream>

int main() {
    const int JUMLAH = 5;
    int nilai[JUMLAH] = {78, 85, 62, 90, 70};

    // Menampilkan seluruh isi array
    std::cout << "Isi array nilai:\n";

    for (int i = 0; i < JUMLAH; ++i) {
        std::cout << "nilai[" << i << "] = "
                  << nilai[i] << '\n';
    }

    // Mengakses elemen pertama dan terakhir
    std::cout << "\nElemen pertama  : "
              << nilai[0] << '\n';

    std::cout << "Elemen terakhir : "
              << nilai[JUMLAH - 1] << '\n';

    // Mengubah nilai elemen array
    nilai[2] = 75;

    std::cout << "Setelah nilai[2] diubah menjadi 75: "
              << nilai[2] << '\n';

    // Menghitung ukuran array menggunakan sizeof
    std::cout << "\nUkuran satu elemen : "
              << sizeof(nilai[0]) << " byte\n";

    std::cout << "Ukuran seluruh array : "
              << sizeof(nilai) << " byte\n";

    std::cout << "Banyak elemen : "
              << sizeof(nilai) / sizeof(nilai[0]) << '\n';

    return 0;
}
