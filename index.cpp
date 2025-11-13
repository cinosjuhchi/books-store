#include <iostream>
#include <iomanip>
using namespace std;	
bool status = true;

// Struktur data untuk menyimpan informasi pelanggan
struct Pelanggan {
	string nama;
	char grade;
};

// Struktur data kategori buku
struct Kategori {
	int id;
	string nama;		
};

// Struktur data buku (memiliki kategori sebagai struct di dalamnya)
struct Buku {
	string judul;
	int stok;
	double harga;
	Kategori kategori;
};

// Daftar kategori tetap
Kategori kategoriList[4] = {
	{1, "Fiksi"},
	{2, "Non-Fiksi"},
	{3, "Pendidikan"},
	{4, "Teknologi"}
};

// Array penyimpanan data buku dan pelanggan
Buku listBuku[100];
int jumlahBuku = 5;
int jumlahPelanggan = 0;	

// Fungsi menampilkan menu utama
void menu() {
	cout<<setw(100)<<setfill('=')<<"="<<endl;	
	cout<<setw(50)<<setfill(' ')<<"Program Toko Buku"<<endl;
	cout<<setw(100)<<setfill('=')<<"="<<endl;	
	cout<<endl;
	cout<<"1. Daftar Buku"<<endl;
	cout<<"2. Pembelian Buku"<<endl;
	cout<<"3. Tambah Data Buku"<<endl;		
	cout<<"4. Total harga buku berdasarkan kategori"<<endl;		
	cout<<"5. Keluar"<<endl;		
	cout<<endl;
}

// Fungsi menentukan grade pelanggan berdasarkan jumlah pembelian
char grade(int totalBeli) {
	if(totalBeli >= 5) return 'A';
	else if(totalBeli >= 3) return 'B';
	else return 'C';
}

// Fungsi untuk menampilkan daftar buku lengkap
void displayBuku(Buku listBuku[], int jumlahBuku) {
	cout<<"DAFTAR BUKU"<<endl;
	cout<<setw(100)<<setfill('-')<<"-"<<endl;		
	cout<<setfill(' ');
	cout << left << setw(5)  << "No"
		 << "| " << left << setw(30) << "Judul Buku"
		 << "| " << left << setw(10) << "Stok"
		 << "| " << left << setw(15) << "Harga"
		 << "| " << left << setw(20) << "Kategori"
		 << endl;

	cout << setfill('-') << setw(100) << "-" << endl;
	cout << setfill(' ');
	
	// Loop menampilkan seluruh buku
	for (int i = 0; i < jumlahBuku; i++) {
		cout << left << setw(5)  << i+1
			 << "| " << left << setw(30) << listBuku[i].judul
			 << "| " << left << setw(10) << listBuku[i].stok
			 << "| " << left << setw(15) << listBuku[i].harga
			 << "| " << left << setw(20) << listBuku[i].kategori.nama
			 << endl;
	}
	cout<<setw(100)<<setfill('-')<<"-"<<endl;	
	cout << endl << endl << endl;
}

// Fungsi proses pembelian dan pembayaran buku
void pembayaranBuku(Pelanggan listPelanggan[]) {
	int jumlahBeli;
	int nomorBuku;
	displayBuku(listBuku, jumlahBuku);

	// Input data pembelian pelanggan
	cout << "INPUT PEMBELIAN" << endl;
	cout << setw(100) << setfill('-') << "-" << endl;
	cout << setfill(' ');
	cout << left << setw(45) << "Masukan nama pembeli" << ": ";
	cin.ignore();
	getline(cin, listPelanggan[jumlahPelanggan].nama);
	cout << left << setw(45) << "Masukan nomor buku yang ingin dibeli" << ": ";	
	cin >> nomorBuku;
	cout << left << setw(45) << "Masukan jumlah buku yang ingin dibeli" << ": ";
	cin >> jumlahBeli;

	// Menentukan grade pelanggan dan menghitung diskon
	listPelanggan[jumlahPelanggan].grade = grade(jumlahBeli);
	double totalHarga = listBuku[nomorBuku - 1].harga * jumlahBeli;
	double diskon = 0;
	string keteranganDiskon = "";
	if (listPelanggan[jumlahPelanggan].grade == 'A') {
		diskon = 0.15 * totalHarga;
		keteranganDiskon = " (15%)";
	} else if (listPelanggan[jumlahPelanggan].grade == 'B') {
		diskon = 0.10 * totalHarga;
		keteranganDiskon = " (10%)";
	} else if (listPelanggan[jumlahPelanggan].grade == 'C' && totalHarga > 90000) {
		diskon = 0.05 * totalHarga;
		keteranganDiskon = " (5%)";
	}

	// Menampilkan ringkasan transaksi
	cout<<setw(100)<<setfill('-')<<"-"<<endl;		
	cout << setfill(' ');
	cout << setw(30)<<left<<"Nama Pembeli" << ": " << listPelanggan[jumlahPelanggan].nama << endl;
	cout << setw(30)<<left<<"Grade Pembeli" << ": " << listPelanggan[jumlahPelanggan].grade << endl;
	cout << setw(30)<<left<<"Judul Buku" << ": " << listBuku[nomorBuku - 1].judul << endl;
	cout << setw(30)<<left<<"Jumlah Pembelian" << ": " << jumlahBeli << endl;
	cout << setw(30)<<left<<"Total Harga" << ": " << totalHarga << endl;
	if(diskon > 0) {
		cout << setw(30)<<left<<"Diskon" + keteranganDiskon << ": " << diskon << endl;
	}
	cout << setw(30)<<left<<"Total Bayar" << ": " << totalHarga - diskon << endl;
	cout<<endl;
	cout<<endl;
	
	// Proses pembayaran dan validasi uang cukup
	cout << "INPUT PEMBAYARAN" << endl;
	cout << setw(100) << setfill('-') << "-" << endl;
	double jumlahBayar;
	cout << setfill(' ');
	while (true) {
		cout << left << setw(35) << "Masukan Jumlah Uang yang Dibayarkan" << ": ";
		cin >> jumlahBayar;
		if (jumlahBayar >= (totalHarga - diskon)) {
			listBuku[nomorBuku - 1].stok -= jumlahBeli; // Kurangi stok buku
			cout << left << setw(35) << "Kembali" << ": " << jumlahBayar - (totalHarga - diskon) << endl;
			break;
		} else {
			cout << "Jumlah Uang yang Dibayarkan Kurang, Coba Lagi!" << endl;
		}
	}
	jumlahPelanggan++;
}

// Fungsi untuk menambah buku baru ke daftar
void tambahDataBuku() {
	cout << "TAMBAH DATA BUKU" << endl;
	cout << setw(100) << setfill('-') << "-" << endl;
	int jumlahTambah;
	cout << left << setw(35) << "Ingin Tambah Berapa Buku?" << ": ";
	cin >> jumlahTambah;

	for (int i = 0; i < jumlahTambah; i++) {
		cin.ignore();
		cout << "Data Buku ke-" << (jumlahBuku + 1) << endl;
		cout << setw(35) << left << "Masukkan judul buku"<< ": ";
		getline(cin, listBuku[jumlahBuku].judul);
		cout << setw(35) << left << "Masukkan stok buku"<< ": ";
		cin >> listBuku[jumlahBuku].stok;			
		cout << setw(35) << left << "Masukkan harga buku"<< ": ";
		cin >> listBuku[jumlahBuku].harga;

		// Validasi input kategori buku
		while (true) {
			cout << setw(35) << left << "Masukkan id kategori buku"<< ": ";
			cin >> listBuku[jumlahBuku].kategori.id;
			if(listBuku[jumlahBuku].kategori.id < 1 || listBuku[jumlahBuku].kategori.id > 4) {
				cout << "ID kategori tidak valid! Silakan masukkan ID yang benar." << endl;
				continue;
			} else {
				listBuku[jumlahBuku].kategori.nama = kategoriList[listBuku[jumlahBuku].kategori.id - 1].nama;
				break;
			}
		}
		jumlahBuku++;
		cout << endl;
	}
	cout << "Data buku berhasil ditambahkan!" << endl;
}

// Fungsi untuk melanjutkan atau menghentikan program
void lanjutkanProgram() {
	char lanjut;
	while(true) {
		cout << "Ulangi program? (Y/N): ";
		cin >> lanjut;
		if(toupper(lanjut) == 'N') {
			status = false;
			break;
		} else if(toupper(lanjut) == 'Y') {
			system("cls");
			break;				
		} else {
			cout << "Pilihan tidak valid! Coba lagi." << endl;
		}
	}
}

// Fungsi rekursif untuk menghitung total harga buku per kategori
double prosesTotalHarga(string namaKategori, int indexBuku) {
	if(indexBuku >= jumlahBuku) return 0;
	if(listBuku[indexBuku].kategori.nama == namaKategori)
		return listBuku[indexBuku].harga + prosesTotalHarga(namaKategori, indexBuku + 1);
	else
		return prosesTotalHarga(namaKategori, indexBuku + 1);
}

// Fungsi untuk menampilkan total harga semua buku dalam kategori tertentu
void hitungTotalHargaPerKategori() {
	string namaKategori;
	bool kategoriValid = false;
	cin.ignore();

	// Validasi nama kategori
	while(!kategoriValid) {
		cout << "Masukan nama kategori buku yang ingin dihitung total harganya: ";						
		getline(cin, namaKategori);
		for(int i = 0; i < 4; i++) {
			if(namaKategori == kategoriList[i].nama) {
				kategoriValid = true;
				break;
			}
			if(i == 3) {
				cout << "Kategori tidak valid! Silakan coba lagi." << endl;
			}
		}	
	}
	
	double totalHarga = prosesTotalHarga(namaKategori, 0);
	cout << "Total harga buku dengan kategori '" << namaKategori << "' adalah: ";

	// Tampilkan detail perhitungan
	if(totalHarga > 0) {
		for(int i = 0; i < jumlahBuku; i++) {
			if(listBuku[i].kategori.nama == namaKategori) {
				cout << listBuku[i].harga;
				if(i < jumlahBuku - 1) cout << " + ";
			}
		}
		cout << " = " << totalHarga << endl;
	} else {
		cout << 0 << endl;
	}
}

int main() {		
	// Inisialisasi data buku awal
	listBuku[0] = {"Marine ford", 10, 50000, {1, "Non-Fiksi"}};
	listBuku[1] = {"Forever Young", 1890, 45000, {1, "Non-Fiksi"}};
	listBuku[2] = {"Spring Day", 7, 91000, {2, "Pendidikan"}};
	listBuku[3] = {"One Piece", 100, 50000, {1, "Non-Fiksi"}};
	listBuku[4] = {"Dynamite", 9, 90000, {2, "Pendidikan"}};

	Pelanggan listPelanggan[100];

	// Loop utama program
	while(status) {
		int pilihan;
		menu();
		cout<<"Pilihan: ";
		cin>>pilihan;

		switch(pilihan) {
			case 1:
				// Menampilkan daftar buku
				system("cls");
				displayBuku(listBuku, jumlahBuku);
				lanjutkanProgram();
				break;
			case 2:
				// Proses pembelian buku
				system("cls");
				pembayaranBuku(listPelanggan);
				lanjutkanProgram();
				break;
			case 3:
				// Menambahkan buku baru
				system("cls");
				tambahDataBuku();
				lanjutkanProgram();
				break;
			case 4:
				// Menghitung total harga buku per kategori (rekursif)
				system("cls");
				hitungTotalHargaPerKategori();
				lanjutkanProgram();
				break;
			case 5:
				// Keluar dari program
				status = false;
				break;
			default:
				cout << "Pilihan tidak valid!" << endl;
				break;
		}
	}
	return 0;
}
