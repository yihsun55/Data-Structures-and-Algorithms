#include <stdio.h>
#include <stdlib.h>

#define MAX_USERS 5000  // user ID [0,4999]

/* define Node */
typedef struct ItemNode {
    int item_id;
    int count;
    struct ItemNode *next;
} ItemNode;

/* global data structure */
typedef struct {
    ItemNode *items;   // item list for every user
    long long total;   // total number of items
} User;

User users[MAX_USERS]; // fixed array

/* Node manipulation */
ItemNode* new_item(int iid, int cnt) {
    ItemNode *n = (ItemNode*)malloc(sizeof(ItemNode));
    if (!n) { perror("malloc"); exit(1); }
    n->item_id = iid;
    n->count = cnt;
    n->next = NULL;
    return n;
}

/* insert or update, maintain item_id ascending ; if <=0 remove */
void add_or_update(ItemNode **head, int iid, int delta) {
    ItemNode **cur = head;
    while (*cur && (*cur)->item_id < iid)
        cur = &(*cur)->next;

    if (*cur && (*cur)->item_id == iid) {
        (*cur)->count += delta;
        if ((*cur)->count <= 0) {  // delete Node
            ItemNode *tmp = *cur;
            *cur = tmp->next;
            free(tmp);
        }
    } else if (delta > 0) {  // add Node
        ItemNode *n = new_item(iid, delta);
        n->next = *cur;
        *cur = n;
    }
}

/* find item Node(reduce calculation) */
ItemNode* find_item(ItemNode *head, int iid) {
    while (head && head->item_id < iid) head = head->next;
    return (head && head->item_id == iid) ? head : NULL;
}

/* free item list */
void free_items(ItemNode *head) {
    while (head) {
        ItemNode *t = head;
        head = head->next;
        free(t);
    }
}

/* Commands */
void cmd_add(int uid, int iid, int cnt) {
    if (uid < 0 || uid >= MAX_USERS || cnt <= 0) return;
    add_or_update(&users[uid].items, iid, cnt);
    users[uid].total += cnt;
}

void cmd_remove(int uid, int iid, int cnt) {
    if (uid < 0 || uid >= MAX_USERS || cnt <= 0) return;
    ItemNode *n = find_item(users[uid].items, iid);
    if (!n) return;
    int before = n->count;
    int dec = (cnt > before) ? before : cnt;
    add_or_update(&users[uid].items, iid, -dec);
    users[uid].total -= dec;
    if (users[uid].total < 0) users[uid].total = 0;
}

void cmd_print(int uid) {
    if (uid < 0 || uid >= MAX_USERS) { puts(""); return; }
    ItemNode *p = users[uid].items;
    int first = 1;
    while (p) {
        if (!first) putchar(' ');
        printf("%d", p->item_id);
        first = 0;
        p = p->next;
    }
    putchar('\n');
}

/* Similarity */
/* Inner Product */
long long dot(ItemNode *a, ItemNode *b) {
    long long d = 0;
    while (a && b) {
        if (a->item_id == b->item_id) {
            d += 1LL * a->count * b->count;
            a = a->next; b = b->next;
        } else if (a->item_id < b->item_id)
            a = a->next;
        else
            b = b->next;
    }
    return d;
}

int cmd_sim(int u1, int u2, int u3) {
    long long t1 = users[u1].total;
    long long t2 = users[u2].total;
    long long t3 = users[u3].total;
    double s12 = 0.0, s13 = 0.0;

    if (t1 > 0 && t2 > 0)
        s12 = (double)dot(users[u1].items, users[u2].items) / (double)(t1 * t2);
    if (t1 > 0 && t3 > 0)
        s13 = (double)dot(users[u1].items, users[u3].items) / (double)(t1 * t3);

    return (s12 >= s13) ? u2 : u3;
}

/* main function */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.txt>\n", argv[0]);
        return 1;
    }

    // initialize
    for (int i = 0; i < MAX_USERS; ++i) {
        users[i].items = NULL;
        users[i].total = 0;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) { perror("fopen"); return 1; }

    char op;
    int u1, u2, u3, i, c;

    while (fscanf(fp, " %c", &op) == 1) {
        if (op == 'a') { fscanf(fp, "%d %d %d", &u1, &i, &c); cmd_add(u1, i, c); }
        else if (op == 'r') { fscanf(fp, "%d %d %d", &u1, &i, &c); cmd_remove(u1, i, c); }
        else if (op == 'p') { fscanf(fp, "%d", &u1); cmd_print(u1); }
        else if (op == 's') { fscanf(fp, "%d %d %d", &u1, &u2, &u3); printf("%d\n", cmd_sim(u1, u2, u3)); }
    }

    fclose(fp);

    // free memory
    for (int i = 0; i < MAX_USERS; ++i)
        free_items(users[i].items);

    return 0;
}