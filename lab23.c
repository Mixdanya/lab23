#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

struct listitem
{
    int number;
    char name[80];
    char date[32];
    int year;
    float power;
    int damaged;
    struct listitem* next;
};

typedef struct listitem* List;

void initlist(List* l);
int isempty(List l);
int length(List l);
void insertback_num(List* l, int val);
void insertback_str(List* l, const char* str, const char* date);
void insertback_moto(List* l, const char* brand, int year, const char* reg_date, float power, int damaged);
void destroyItem(List* l, List node);
List getitem_str(List l, const char* brand);
void print_num_list(List l);
void print_history(List l);
void print_motos(List l, int only_damaged);
void freelist(List* l);
List merge_sorted(List a, List b);
void split_list(List source, List* front, List* back);
void merge_sort(List* head_ref);
int task2_simple();
int task2_medium();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task2_simple();
    task2_medium();
    dz();
    return 0;
}

void initlist(List* l)
{
    *l = NULL;
}

int isempty(List l)
{
    return l == NULL;
}

int length(List l)
{
    int cnt = 0;
    while (l != NULL)
    {
        cnt++;
        l = l->next;
    }
    return cnt;
}

void insertback_num(List* l, int val)
{
    List node = (List)calloc(1, sizeof(struct listitem));
    List cur;
    if (node == NULL) return;
    node->number = val;
    if (*l == NULL)
    {
        *l = node;
        return;
    }
    cur = *l;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = node;
}

void insertback_str(List* l, const char* str, const char* date)
{
    List node = (List)calloc(1, sizeof(struct listitem));
    List cur;
    if (node == NULL) return;
    strcpy(node->name, str);
    strcpy(node->date, date);
    if (*l == NULL)
    {
        *l = node;
        return;
    }
    cur = *l;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = node;
}

void insertback_moto(List* l, const char* brand, int year, const char* reg_date, float power, int damaged)
{
    List node = (List)calloc(1, sizeof(struct listitem));
    List cur;
    if (node == NULL) return;
    strcpy(node->name, brand);
    strcpy(node->date, reg_date);
    node->year = year;
    node->power = power;
    node->damaged = damaged;
    if (*l == NULL)
    {
        *l = node;
        return;
    }
    cur = *l;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = node;
}

void destroyItem(List* l, List node)
{
    List cur;
    if (*l == NULL || node == NULL) return;
    if (*l == node)
    {
        *l = node->next;
        free(node);
        return;
    }
    cur = *l;
    while (cur->next != NULL && cur->next != node)
        cur = cur->next;
    if (cur->next == node)
    {
        cur->next = node->next;
        free(node);
    }
}

List getitem_str(List l, const char* brand)
{
    while (l != NULL)
    {
        if (strcmp(l->name, brand) == 0)
            return l;
        l = l->next;
    }
    return NULL;
}

void print_num_list(List l)
{
    if (l == NULL)
    {
        printf("(пусто)\n");
        return;
    }
    while (l != NULL)
    {
        printf("%d ", l->number);
        l = l->next;
    }
    printf("\n");
}

void print_history(List l)
{
    int idx = 1;
    if (l == NULL)
    {
        printf("(пусто)\n");
        return;
    }
    while (l != NULL)
    {
        printf("%d. %s [%s]\n", idx++, l->name, l->date);
        l = l->next;
    }
}

void print_motos(List l, int only_damaged)
{
    int idx = 1;
    while (l != NULL)
    {
        if (!only_damaged || l->damaged)
        {
            printf("%d. %-18s | %d | %s | %.1f л.с. | повр: %s\n",
                idx++, l->name, l->year, l->date, l->power, l->damaged ? "да" : "нет");
        }
        l = l->next;
    }
}

void freelist(List* l)
{
    List tmp;
    while (*l != NULL)
    {
        tmp = *l;
        *l = (*l)->next;
        free(tmp);
    }
}

int task2_simple()
{
    List l, last;
    int val;
    printf("\nЗадание 2\n");
    initlist(&l);
    printf("Введите 11 чисел: ");
    for (int i = 0; i < 11; i++)
    {
        scanf("%d", &val);
        insertback_num(&l, val);
    }
    printf("До удаления (%d): ", length(l));
    print_num_list(l);

    if (!isempty(l))
        destroyItem(&l, l);
    if (!isempty(l))
    {
        last = l;
        while (last->next != NULL)
            last = last->next;
        destroyItem(&l, last);
    }
    printf("После удаления (%d): ", length(l));
    print_num_list(l);
    freelist(&l);
    return 0;
}

int task2_medium()
{
    List history, cur, next;
    char target_date[32];
    printf("\nЗадание 2 (история браузера)\n");
    initlist(&history);
    insertback_str(&history, "google.com", "12.12.2026");
    insertback_str(&history, "youtube.com", "13.12.2026");
    insertback_str(&history, "vk.com", "12.12.2026");
    insertback_str(&history, "yandex.ru", "13.12.2026");

    printf("История до удаления:\n");
    print_history(history);

    printf("Введите дату для удаления (например 12.12.2026): ");
    scanf("%31s", target_date);
    cur = history;
    while (cur != NULL)
    {
        next = cur->next;
        if (strcmp(cur->date, target_date) == 0)
            destroyItem(&history, cur);
        cur = next;
    }
    printf("История после удаления:\n");
    print_history(history);
    freelist(&history);
    return 0;
}

List merge_sorted(List a, List b)
{
    List result = NULL;
    if (a == NULL) return b;
    if (b == NULL) return a;
    if (a->power >= b->power)
    {
        result = a;
        result->next = merge_sorted(a->next, b);
    }
    else
    {
        result = b;
        result->next = merge_sorted(a, b->next);
    }
    return result;
}

void split_list(List source, List* front, List* back)
{
    List fast, slow;
    if (source == NULL || source->next == NULL)
    {
        *front = source;
        *back = NULL;
        return;
    }
    slow = source;
    fast = source->next;
    while (fast != NULL)
    {
        fast = fast->next;
        if (fast != NULL)
        {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

void merge_sort(List* head_ref)
{
    List head = *head_ref;
    List a, b;
    if (head == NULL || head->next == NULL)
        return;
    split_list(head, &a, &b);
    merge_sort(&a);
    merge_sort(&b);
    *head_ref = merge_sorted(a, b);
}

int dz()
{
    List motos, found;
    char query[64];
    printf("\nЗадание 3\n");
    initlist(&motos);
    insertback_moto(&motos, "Yamaha_R1", 2020, "12.04.2021", 200.0f, 1);
    insertback_moto(&motos, "Honda_CBR600", 2018, "05.06.2019", 118.0f, 0);
    insertback_moto(&motos, "Kawasaki_Ninja", 2022, "20.03.2022", 150.0f, 1);
    insertback_moto(&motos, "Ducati_Panigale", 2021, "11.08.2021", 214.0f, 1);

    printf("До сортировки:\n");
    print_motos(motos, 0);

    merge_sort(&motos);
    printf("Поврежденные по убыванию мощности:\n");
    print_motos(motos, 1);

    printf("Марка для поиска: ");
    scanf("%63s", query);
    found = getitem_str(motos, query);
    if (found != NULL)
        printf("Найден: %s, %d г., %.1f л.с.\n", found->name, found->year, found->power);
    else
        printf("Не найден.\n");
    freelist(&motos);
    return 0;
}
