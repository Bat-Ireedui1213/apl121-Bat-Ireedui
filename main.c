
#include <stdio.h>

int main(void) {
    int guests, perPerson;
    int totalBuuz;
    int family[3];
    int i, j, temp;
    int dailyBuuz, remainder;
    double flour, meat, minutes;

    printf("=== TSAGAAN SARIIN BUUZ ===\n");

    /* 1. Zochdiin toog shalgah */
    do {
        printf("Zochdiin too (1-1000): ");
        if (scanf("%d", &guests) != 1) {
            printf("Buruu orolt! Buhel too oruulna uu.\n");
            return 1;
        }
    } while (guests < 1 || guests > 1000);

    /* 2. Neg hund nogdoh buuz */
    do {
        printf("Neg hund nogdoh buuz (1-100): ");
        if (scanf("%d", &perPerson) != 1) {
            printf("Buruu orolt! Buhel too oruulna uu.\n");
            return 1;
        }
    } while (perPerson < 1 || perPerson > 100);

    /* 3. Niit buuz ba orts */
    totalBuuz = guests * perPerson;

    flour = totalBuuz * 25.0 / 1000.0;
    meat = totalBuuz * 30.0 / 1000.0;
    minutes = totalBuuz * 20.0 / 100.0;

    printf("\n--- BUUZNY TOOTSOO ---\n");
    printf("Niit buuz: %d shirheg\n", totalBuuz);
    printf("Guril: %.2f kg\n", flour);
    printf("Mah: %.2f kg\n", meat);
    printf("Belteh hugatsaa: %.0f minut\n", minutes);

    /* 4. Buuzny hemjeegeer angilah */
    if (totalBuuz <= 100) {
        printf("Angilal: Baga hemjee\n");
    } else if (totalBuuz <= 500) {
        printf("Angilal: Dund hemjee\n");
    } else {
        printf("Angilal: Ih hemjee\n");
    }

    /* 5. Shiniin 1-5-nii husnegt */
    dailyBuuz = totalBuuz / 5;
    remainder = totalBuuz % 5;

    printf("\n--- SHINIIN 1-5-NII HUSNEGT ---\n");
    printf("%-12s %10s\n", "Ud ur", "Buuz");

    for (i = 1; i <= 5; i++) {
        int today = dailyBuuz;
        if (i <= remainder) {
            today++;
        }
        printf("%-12d %10d\n", i, today);
    }

    /* 6. Gurvan ailyn buuznii too */
    printf("\n--- GURVAN AIL ---\n");

    for (i = 0; i < 3; i++) {
        do {
            printf("%d-r ailyn buuznii too (1-100000): ", i + 1);
            if (scanf("%d", &family[i]) != 1) {
                printf("Buruu orolt! Buhel too oruulna uu.\n");
                return 1;
            }
        } while (family[i] < 1 || family[i] > 100000);
    }

    /* Ihesees baga ruu erembleh */
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (family[i] < family[j]) {
                temp = family[i];
                family[i] = family[j];
                family[j] = temp;
            }
        }
    }

    printf("\nIhesees baga ruu:\n");
    for (i = 0; i < 3; i++) {
        printf("%d-r bair: %d buuz\n", i + 1, family[i]);
    }

    /* Arithmetic ba logic uildliin jishee */
    if (guests >= 1 && guests <= 1000) {
        printf("\nZochdiin orolt zuv baina.\n");
    }

    printf("Program duuslaa.\n");

    return 0;
}
b2/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MAX 100
#define DAYS 3
#define FILE_PATH "data/families.txt"
#define BUUZ_PER_GUEST 8
#define MEAT_G_PER_BUUZ 25
#define FLOUR_G_PER_BUUZ 15

typedef struct {
    int id;
    char name[50];
    char address[80];
    int day;     
    int guests;
} Family;

int read_line(const char *prompt, char *buf, int size) {
    char *nl;
    int c;
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) { buf[0] = '\0'; return 0; }
    nl = strchr(buf, '\n');
    if (nl) *nl = '\0';
    else while ((c = getchar()) != '\n' && c != EOF) ;  
    return 1;
}
int read_int(const char *prompt, int min, int max) {
    char buf[32], *end;
    long v;
    while (1) {
        if (!read_line(prompt, buf, sizeof buf)) return min;  /* EOF */
        v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max) return (int)v;
        printf("Алдаа: %d-%d хоорондох бүхэл тоо оруулна уу.\n", min, max);
    }
}

void read_text(const char *prompt, char *buf, int size) {
    while (1) {
        if (!read_line(prompt, buf, size)) { strcpy(buf, "-"); return; }
        if (strlen(buf) > 0 && strchr(buf, '|') == NULL) return;
        printf("Алдаа: хоосон байж болохгүй, '|' тэмдэг хэрэглэж болохгүй.\n");
    }
}

/* ---------- Файл ---------- */
int load_data(Family f[]) {
    FILE *fp = fopen(FILE_PATH, "r");
    Family t;
    int n = 0;
    if (!fp) return 0;
    while (n < MAX && fscanf(fp, " %d|%49[^|]|%79[^|]|%d|%d",
           &t.id, t.name, t.address, &t.day, &t.guests) == 5) {
        if (t.day >= 1 && t.day <= DAYS && t.guests >= 1) f[n++] = t;
    }
    fclose(fp);
    return n;
}

void save_data(const Family f[], int n) {
    int i;
    FILE *fp = fopen(FILE_PATH, "w");
    if (!fp) { printf("Алдаа: %s файлыг бичиж чадсангүй (data/ хавтас байгаа юу?).\n", FILE_PATH); return; }
    for (i = 0; i < n; i++)
        fprintf(fp, "%d|%s|%s|%d|%d\n", f[i].id, f[i].name, f[i].address, f[i].day, f[i].guests);
    fclose(fp);
    printf("%d айлыг хадгаллаа.\n", n);
}

/* ---------- Үндсэн үйлдлүүд ---------- */
void add_family(Family f[], int *n) {
    int i, maxid = 0;
    Family *p;
    if (*n >= MAX) { printf("Жагсаалт дүүрсэн (%d).\n", MAX); return; }
    for (i = 0; i < *n; i++) if (f[i].id > maxid) maxid = f[i].id;
    p = &f[*n];
    p->id = maxid + 1;
    read_text("Айлын нэр: ", p->name, sizeof p->name);
    read_text("Хаяг: ", p->address, sizeof p->address);
    p->day = read_int("Золгох өдөр (1-3, Шинийн хэддэх өдөр): ", 1, DAYS);
    p->guests = read_int("Зочдын тоо (1-50): ", 1, 50);
    (*n)++;
    printf("Нэмэгдлээ. ID = %d\n", p->id);
}

void print_family(const Family *p) {
    printf("#%d | %s | %s | Шинийн %d | %d хүн\n", p->id, p->name, p->address, p->day, p->guests);
}

void list_families(const Family f[], int n) {
    int i;
    if (n == 0) { printf("Жагсаалт хоосон байна.\n"); return; }
    for (i = 0; i < n; i++) print_family(&f[i]);
}