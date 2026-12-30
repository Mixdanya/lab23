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
List merge_sorted_power_desc(List a, List b);
void split_list(List source, List* front, List* back);
void merge_sort_power_desc(List* head_ref);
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
    strncpy(node->name, str, sizeof(node->name) - 1);
    strncpy(node->date, date, sizeof(node->date) - 1);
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
    strncpy(node->name, brand, sizeof(node->name) - 1);
    strncpy(node->date, reg_date, sizeof(node->date) - 1);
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
        printf("(история пуста)\n");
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
    int i, val;
    printf("\nЗадание 2 (простой уровень, вариант 20 mod 10 = 10)\n");
    initlist(&l);
    printf("Введите 11 целых чисел: ");
    for (i = 0; i < 11; i++)
    {
        if (scanf("%d", &val) != 1) break;
        insertback_num(&l, val);
    }
    printf("Исходный список (%d): ", length(l));
    print_num_list(l);

    if (!isempty(l))
    {
        destroyItem(&l, l);
    }
    if (!isempty(l))
    {
        last = l;
        while (last->next != NULL)
            last = last->next;
        destroyItem(&l, last);
    }
    printf("После удаления первого и последнего (%d): ", length(l));
    print_num_list(l);
    freelist(&l);
    return 0;
}

int task2_medium()
{
    List history, cur, next;
    char target_date[32];
    printf("\nЗадание 2 (средний уровень, вариант 20 mod 8 = 4: история браузера)\n");
    initlist(&history);
    insertback_str(&history, "https://github.com/Mixdanya", "2026-12-29");
    insertback_str(&history, "https://sites.google.com/view/course-of-study1-c", "2026-12-30");
    insertback_str(&history, "https://en.cppreference.com/w/c", "2026-12-29");
    insertback_str(&history, "https://gcc.gnu.org", "2026-12-30");

    printf("История до удаления:\n");
    print_history(history);

    printf("Введите дату для удаления (например 2026-12-29): ");
    if (scanf("%31s", target_date) == 1)
    {
        cur = history;
        while (cur != NULL)
        {
            next = cur->next;
            if (strcmp(cur->date, target_date) == 0)
            {
                destroyItem(&history, cur);
            }
            cur = next;
        }
    }
    printf("История после удаления:\n");
    print_history(history);
    freelist(&history);
    return 0;
}

List merge_sorted_power_desc(List a, List b)
{
    List result = NULL;
    if (a == NULL) return b;
    if (b == NULL) return a;
    if (a->power >= b->power)
    {
        result = a;
        result->next = merge_sorted_power_desc(a->next, b);
    }
    else
    {
        result = b;
        result->next = merge_sorted_power_desc(a, b->next);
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

void merge_sort_power_desc(List* head_ref)
{
    List head = *head_ref;
    List a, b;
    if (head == NULL || head->next == NULL)
        return;
    split_list(head, &a, &b);
    merge_sort_power_desc(&a);
    merge_sort_power_desc(&b);
    *head_ref = merge_sorted_power_desc(a, b);
}

int dz()
{
    List motos, found;
    char query[64];
    printf("\nЗадание 3* / ДЗ (список Мотоциклов, сортировка слиянием по убыванию мощности)\n");
    initlist(&motos);
    insertback_moto(&motos, "Yamaha_R1", 2020, "12.04.2021", 200.0f, 1);
    insertback_moto(&motos, "Honda_CBR600", 2018, "05.06.2019", 118.0f, 0);
    insertback_moto(&motos, "Kawasaki_Ninja", 2022, "20.03.2022", 150.0f, 1);
    insertback_moto(&motos, "Ducati_Panigale", 2021, "11.08.2021", 214.0f, 1);

    printf("Все мотоциклы до сортировки:\n");
    print_motos(motos, 0);

    merge_sort_power_desc(&motos);
    printf("Поврежденные мотоциклы по убыванию мощности:\n");
    print_motos(motos, 1);

    printf("Введите марку для поиска: ");
    if (scanf("%63s", query) == 1)
    {
        found = getitem_str(motos, query);
        if (found != NULL)
            printf("Найден: %s, %d г., %.1f л.с.\n", found->name, found->year, found->power);
        else
            printf("Мотоцикл %s не найден.\n", query);
    }
    freelist(&motos);
    return 0;
}
