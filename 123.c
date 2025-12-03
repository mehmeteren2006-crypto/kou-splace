#include <stdio.h>   // 1. Giriþ/Çýkýþ kütüphanesi (printf için)
#include <stdlib.h>  // 2. Standart kütüphane (malloc, free için)
#include <string.h>  // 3. Metin kütüphanesi (strcpy için)

// kiþileri ayarla
typedef struct Contact {
    char name[50];         // Ýsim verisi (Yük)
    char phone[20];        // Telefon verisi (Yük)
    struct Contact *next;  // Kanca 
} Contact;

// (HEAD POINTER)
Contact *head = NULL; 

//  Kiþiyi ÜRETÝM FONKSÝYONU
Contact* createNode(char *name, char *phone) {
    // RAM'den yer iste
    Contact* newContact = (Contact*)malloc(sizeof(Contact));
    
    // Hafýza kontrolü
    if (newContact == NULL) {
        printf("Hata: Hafiza dolu!\n");
        exit(1);
    }

    // Verileri yükle
    strcpy(newContact->name, name);
    strcpy(newContact->phone, phone);
    newContact->next = NULL; // Þimdilik arkasý boþ

    return newContact; // Vagonun adresini döndür
}

//  Yeni contact ekleme
void addContact(char *name, char *phone) {
    Contact *newNode = createNode(name, phone); // contact üret

    // Durum A: contact yoksa
    if (head == NULL) {
        head = newNode; // contact artýk boþ
    } 
    // Durum B: kiþi varsa arkasýna git
    else {
        Contact *temp = head; // Gezgin bir pointer (fener) al
        
        // sona kadar ilerle
        while (temp->next != NULL) {
            temp = temp->next; // Bir sonrakine atla
        }
        
        // yeni kiþiyi ekle
        temp->next = newNode;
    }
    printf("%s eklendi.\n", name);
}

//  LÝSTELEME FONKSÝYONU
void displayList() {
    Contact *temp = head; //  en baþa tut

    printf("\n--- LISTE ---\n");
    while (temp != NULL) { // Tren bitene kadar
        printf("%s -> %s\n", temp->name, temp->phone);
        temp = temp->next; // Bir sonraki vagona geç
    }
    printf("-------------\n");
}


int main() {
    int secim;          // Menüden ne seçtiðini tutacak sayý
    char isim[50];      // Kullanýcýnýn gireceði geçici isim
    char tel[20];       // Kullanýcýnýn gireceði geçici telefon

    
    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Yeni Kisi Ekle\n");
        printf("2. Rehberi Listele\n");
        printf("3. Cikis\n");
        printf("Seciminizi yapin: ");
        
        
        scanf("%d", &secim);

        if (secim == 1) {
            
            printf("Isim giriniz (Bosluksuz): ");
            
            scanf("%s", isim); 

            printf("Telefon giriniz: ");
            scanf("%s", tel);

            
            addContact(isim, tel);
        }
        else if (secim == 2) {
            
            displayList();
        }
        else if (secim == 3) {
            printf("Programdan cikiliyor...\n");
            break; 
        }
        else {
            printf("Hatali secim! Tekrar deneyin.\n");
        }
    }

    return 0;
}
