#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
using namespace std;

struct dataRoti{ 
	int id;
	char namaRoti[50];
	int hargaRoti;
	int stokRoti;
}; 

string lastNama = "";
int lastHarga = 0, lastJumlah = 0, lastTotal = 0;

void bubbleSort(dataRoti r[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {

            if(r[j].hargaRoti > r[j+1].hargaRoti) {
                dataRoti temp = r[j];
                r[j] = r[j+1];
                r[j+1] = temp;
            }
        }
    }
}

void quickSort(dataRoti r[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = r[(left+right)/2].hargaRoti;

    while(i <= j) {
        while(r[i].hargaRoti > pivot) i++;   
        while(r[j].hargaRoti < pivot) j--;   

        if(i <= j) {
            dataRoti temp = r[i];
            r[i] = r[j];
            r[j] = temp;
            i++;
            j--;
        }
    }

    if(left < j)
        quickSort(r,left,j);

    if(i < right)
        quickSort(r,i,right);
}

void tampilRoti(dataRoti r[], int n) {
    for(int i = 0; i < n; i++) {

        cout << "ID    : " << r[i].id << endl;
        cout << "Nama  : " << r[i].namaRoti << endl;
        cout << "Harga : " << r[i].hargaRoti << endl;
        cout << "Stok  : " << r[i].stokRoti << endl;
        cout << endl;
    }
}

int sequentialSearch(dataRoti r[], int n, string cari){
    for(int i = 0; i < n; i++){
        if(cari == r[i].namaRoti){
            return i;
        }
    }
    return -1;
}

int binarySearch(dataRoti r[], int n, string cari){
    int left = 0, right = n-1;

    while(left <= right){
        int mid = (left + right)/2;

        if(cari == r[mid].namaRoti)
            return mid;
        else if(cari < r[mid].namaRoti)
            right = mid - 1;
        else
            left = mid + 1;
    }

    return -1;
}
	
void sortNama(dataRoti r[], int n){
    for(int i = 0; i < n-1; i++){
        for(int j = 0; j < n-i-1; j++){
            if(strcmp(r[j].namaRoti, r[j+1].namaRoti) > 0){
                dataRoti temp = r[j];
                r[j] = r[j+1];
                r[j+1] = temp;
            }
        }
    }
}

void tambahRoti() {
    FILE *file;
    dataRoti *d;
    int n, i;
    int idTerakhir = 0;
    dataRoti temp;

    file = fopen("roti.txt","r");
    if(file != NULL){
        while(fscanf(file,"%d|%[^|]|%d|%d",
            &temp.id,
            temp.namaRoti,
            &temp.hargaRoti,
            &temp.stokRoti) != EOF){
            
            if(temp.id > idTerakhir){
                idTerakhir = temp.id;
            }
        }
        fclose(file);
    }

    cout << "Masukkan jumlah data roti: ";
    cin >> n;
    cin.ignore();
    cout << endl;

    file = fopen("roti.txt","a");
    if(file == NULL){
        cout << "File gagal dibuka!" << endl;
        return;
    }

    for(i = 0; i < n; i++){
        d = new dataRoti;

        d->id = idTerakhir + 1; 
        idTerakhir++;

        cout << "ID Roti : " << d->id << endl;

        cout << "Nama Roti : ";
        cin.getline(d->namaRoti,50);

        cout << "Harga Roti : ";
        cin >> d->hargaRoti;

        cout << "Stok Roti : ";
        cin >> d->stokRoti;
        cin.ignore();

        fprintf(file,"%d|%s|%d|%d\n",
            d->id,
            d->namaRoti,
            d->hargaRoti,
            d->stokRoti);

        delete d;
        cout << endl;
    }

    fclose(file);

    cout << "\nData telah tersimpan!\n";
    system("pause");
    system("cls");
}

void lihatRoti() {
    FILE *file;
    dataRoti r[100];
    int n = 0;
    int metode;

    file = fopen("roti.txt","r");
    if(file == NULL){
        cout << "Data roti belum ada!" << endl;
        return;
    }

    while (fscanf(file, "%d|%[^|]|%d|%d",
           &r[n].id,
           r[n].namaRoti,
           &r[n].hargaRoti,
           &r[n].stokRoti) != EOF) {

        n++;
    }

    fclose(file);
    
    if(n == 0){
        cout << "Data roti kosong!" << endl;
        system("pause");
		system("cls");
        return;
    }

    cout << "Jumlah data roti: " << n << endl;
    cout << "Pilih Metode Lihat:" << endl;
    cout << "1. Ascending" << endl;
    cout << "2. Descending" << endl;
    cout << "Masukkan metode: ";
    cin >> metode;
    cout << endl;

    if(metode == 1) {
        bubbleSort(r,n);
    }
    else if(metode == 2) {
        quickSort(r,0,n-1);
    }
    else {
        cout << "Metode tidak valid!" << endl;
        system("pause");
		system("cls");
        return;
    }

    tampilRoti(r,n);
    system("pause");  
	system("cls");   
}
	
void editRoti() {
    FILE *file = fopen("roti.txt","r");
    FILE *temp = fopen("temp.txt","w");

    dataRoti r[100];
    int n = 0, target;
    bool ditemukan = false;

    if(file == NULL){
        cout << "Data roti belum ada!" << endl;
        return;
    }

    if(temp == NULL){
        cout << "File sementara gagal dibuat!" << endl;
        fclose(file);
        return;
    }

    while(fscanf(file, "%d|%[^|]|%d|%d",
           &r[n].id,
           r[n].namaRoti,
           &r[n].hargaRoti,
           &r[n].stokRoti) != EOF) {

        n++;
    }
    
    fclose(file);

    if(n == 0){
        cout << "Data roti kosong!" << endl;
        fclose(temp);
        remove("temp.txt");
        return;
    }

    cout << "Jumlah data roti: " << n << endl;
    cout << "Masukkan ID roti yang ingin diedit: ";
    cin >> target;
    cin.ignore();
    cout << endl;

    for(int i = 0; i < n; i++) {
        if(r[i].id == target) {  
            ditemukan = true;

            cout << "  Data ditemukan!  " << endl;
            cout << "===== Data Lama =====" << endl;
            cout << "ID        : " << r[i].id << endl;
            cout << "Nama Roti : " << r[i].namaRoti << endl;
            cout << "Harga     : " << r[i].hargaRoti << endl;
            cout << "Stok      : " << r[i].stokRoti << endl;

            cout << "===== Data Baru =====" << endl;
            cout << "Nama Roti : ";
            cin.getline(r[i].namaRoti, 50);
            cout << "Harga     : ";
            cin >> r[i].hargaRoti;
            cout << "Stok      : ";
            cin >> r[i].stokRoti;
            cin.ignore();
            cout << endl;
        }

			fprintf(temp,"%d|%s|%d|%d\n",
            r[i].id,
            r[i].namaRoti,
            r[i].hargaRoti,
            r[i].stokRoti);
    }

    fclose(temp);

    if(!ditemukan){
        cout << "Data tidak ditemukan!" << endl;
        remove("temp.txt");
        return;
    }

    remove("roti.txt");
    rename("temp.txt","roti.txt");

    cout << "Data roti berhasil diperbarui!" << endl;
    system("pause");
	system("cls");
}

void cariRoti(){
    FILE *file;
    dataRoti r[100];
    int n=0, metode, index;
    string cari;

    file = fopen("roti.txt","r");
    if(file == NULL){
        cout << "Data belum ada!" << endl;
        return;
    }

    while(fscanf(file, "%d|%[^|]|%d|%d",
           &r[n].id,
           r[n].namaRoti,
           &r[n].hargaRoti,
           &r[n].stokRoti) != EOF) {
        n++;
    }

    fclose(file);

    if(n == 0){
        cout << "Data roti kosong!" << endl;
        return;
    }

    cout << "Jumlah data roti: " << n << endl << endl;

    cout << "Pilih Metode:" << endl;
    cout << "1. Sequential" << endl;
    cout << "2. Binary" << endl;
    cout << "Masukkan metode: ";
    cin >> metode;
    cin.ignore();
    cout << endl;

    cout << "Masukkan nama roti yang dicari: ";
    getline(cin, cari);
    cout << endl;

    if(metode == 1) {
        index = sequentialSearch(r,n,cari);
    }
    else if(metode == 2) {
        sortNama(r,n);        
        index = binarySearch(r,n,cari);
    }
    else {
        cout << "Metode tidak valid!" << endl;
        system("pause");
        system("cls");
        return;
    }

    if(index != -1){
        cout << "Roti ditemukan!" << endl;
        cout << "Nama  : " << r[index].namaRoti << endl;
        cout << "Harga : " << r[index].hargaRoti << endl;
        cout << "Stok  : " << r[index].stokRoti << endl;
    } 
    else {
        cout << "Roti tidak ditemukan!" << endl;
    }

    cout << endl;
    system("pause");
    system("cls");
}

void invoiceRoti(){
    cout << "===== STRUK PEMBELIAN =====" << endl;

    if(lastJumlah == 0){
        cout << "Belum ada transaksi pembelian!" << endl;
    } else {
        cout << "Nama Roti : " << lastNama << endl;
        cout << "Harga     : " << lastHarga << endl;
        cout << "Jumlah    : " << lastJumlah << endl;
        cout << "Total     : " << lastTotal << endl;
    }

    cout << "===========================" << endl;
    cout << endl;

    system("pause");
    system("cls");
}
		
void beliRoti(){
    FILE *file, *temp;
    dataRoti r[100];
    int n = 0, metode, pilih, jumlah;
    bool ditemukan = false;

    file = fopen("roti.txt","r");
    if(file == NULL){
        cout << "Data roti belum ada!" << endl;
        system("pause");
        system("cls");
        return;
    }

    while(fscanf(file, "%d|%[^|]|%d|%d",
           &r[n].id,
           r[n].namaRoti,
           &r[n].hargaRoti,
           &r[n].stokRoti) != EOF) {

        n++;
    }
    fclose(file);

    if(n == 0){
        cout << "Data kosong!" << endl;
        system("pause");
        system("cls");
        return;
    }

    cout << "Jumlah data roti: " << n << endl;
    cout << "Pilih Metode Lihat: " << endl;
    cout << "1. Ascending" << endl;
    cout << "2. Descending" << endl;
    cout << "Masukkan metode: ";
    cin >> metode;
    cout << endl;

    if(metode == 1) bubbleSort(r,n);
    else if(metode == 2) quickSort(r,0,n-1);
    else {
        cout << "Metode tidak valid!" << endl;
        system("pause");
        system("cls");
        return;
    }

    tampilRoti(r,n);

    cout << "Masukkan ID roti yang ingin dibeli: ";
    cin >> pilih;
    cout << "Masukkan jumlah beli: ";
    cin >> jumlah;
    cout << endl;

    temp = fopen("temp.txt","w");
    if(temp == NULL){
        cout << "File gagal dibuat!" << endl;
        system("pause");
        system("cls");
        return;
    }

    for(int i=0;i<n;i++){
        if(r[i].id == pilih){
            ditemukan = true;

            if(jumlah > r[i].stokRoti){
                cout << "Stok tidak cukup!" << endl;
                system("pause");
				system("cls");
				fclose(temp);
                remove("temp.txt"); 
                return;        
            } else {
                r[i].stokRoti -= jumlah;

                lastNama = r[i].namaRoti;
                lastHarga = r[i].hargaRoti;
                lastJumlah = jumlah;
                lastTotal = jumlah * r[i].hargaRoti;

                cout << "Pembelian berhasil! Silakan pilih menu Invoice untuk mencetak struk." << endl;
                system("pause");
				system("cls");
            }
        }

			fprintf(temp,"%d|%s|%d|%d\n",
            r[i].id,
            r[i].namaRoti,
            r[i].hargaRoti,
            r[i].stokRoti);
    }

    fclose(temp);

    if(!ditemukan){
        cout << "ID tidak ditemukan!" << endl;
        system("pause");    
        system("cls");      
        remove("temp.txt");
        return;
    }

    remove("roti.txt");
    rename("temp.txt","roti.txt");
}	

void menuKaryawan() {
	int pilih;
	
	do {
        cout << "===========================" << endl;
		cout << "       WELCOME BAKER!      " << endl;
		cout << "===========================" << endl;
        cout << "1. Tambah menu roti" << endl;
        cout << "2. Lihat menu roti" << endl;
        cout << "3. Edit menu roti" << endl;
        cout << "4. Logout" << endl;
        cout << "Masukkan menu: ";
        cin >> pilih;
        cout << endl;

        switch(pilih) {
            case 1:
				system("cls");   
                tambahRoti();
                break;
            case 2:
				system("cls");   
				lihatRoti();
                break;
            case 3:
				system("cls");   
				editRoti();
                break;
            case 4:
                cout << "Terima kasih Baker, selamat beristirahat!" << endl;
                exit(0);
                
            default: 
				cout << "Menu tidak tersedia!" << endl;
				system("pause");
				system("cls");
			}

    } while(true);
}

void menuPembeli() {
	int pilih2;
	
	do {
        cout << "===========================" << endl;
		cout << "       WELCOME BUYER!      " << endl;
		cout << "===========================" << endl;
        cout << "1. Cari roti" << endl;
        cout << "2. Beli roti" << endl;
        cout << "3. Invoice roti" << endl;
        cout << "4. Logout" << endl;
        cout << "Masukkan menu: ";
        cin >> pilih2;
        cout << endl;

        switch(pilih2) {
            case 1:
				system("cls");
				cariRoti();
                break;
            case 2:
				system("cls");
				beliRoti();
                break;
            case 3:
				system("cls");
				invoiceRoti();
                break;
            case 4:
                cout << "Terima kasih telah berbelanja di sini, semoga harimu Minggu terus!" << endl;
                exit(0);
                
            default:
                cout << "Menu tidak tersedia!" << endl;
                system("pause");
				system("cls");
			}
			
    } while(true);
}

void loginKaryawan() {
	string user, pass;
	
	do {
		cout << "===============================" << endl;
		cout << "         Halo Karyawan!        " << endl;
		cout << "Silakan login untuk melanjutkan" << endl;
		cout << "===============================" << endl;
		cout << "Masukkan Username: ";
		cin >> user;
		cout << "Masukkan Password: ";
		cin >> pass;
		cout << endl;
	
		if(user == "kry" && pass == "123") {
			system("cls");  
			menuKaryawan();
			return;
		} else {
			cout << "Username atau password salah!" << endl;
			cout << "Silakan coba lagi!" << endl;
            system("pause");
            system("cls");
		}
	} while (user != "kry" || pass != "123");
}

int main() {
	int menu;
	
	do {
		cout << "===========================" << endl;
		cout << "WELCOME TO WARM LOAF BAKERY" << endl;
		cout << "===========================" << endl;
		cout << "1. Masuk sebagai karyawan" << endl;
		cout << "2. Masuk sebagai pembeli" << endl;
		cout << "Masukkan menu: ";
		cin >> menu;
		
		if (menu == 1) {
		system("cls");  
		loginKaryawan();
		} else if (menu == 2) {
		system("cls");  
		menuPembeli();
		} else {
		cout << "Menu tidak tersedia!" << endl; 
		}

		system("pause");
	    system("cls");

		} while (menu != 0);

		return 0;
}
