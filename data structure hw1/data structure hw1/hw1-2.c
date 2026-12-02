#include <stdio.h>
#include <stdlib.h>

/* define Node */
typedef struct ItemNode {
    int item_id;
    int count;
    struct ItemNode *next;
} ItemNode;

typedef struct UserNode {
    int user_id;
    ItemNode *items;   // item list of a user
    long long total;   // total number of items
    struct UserNode *next;
} UserNode;

UserNode *users_head = NULL; 

/* Node manipulation */
ItemNode* new_item(int iid, int cnt) {
    ItemNode *n = (ItemNode*)malloc(sizeof(ItemNode));
    if (!n) { perror("malloc"); exit(1); }
    n->item_id = iid;
    n->count = cnt;
    n->next = NULL;
    return n;
}

UserNode* new_user(int uid) {
    UserNode *n = (UserNode*)malloc(sizeof(UserNode));
    if (!n) { perror("malloc"); exit(1); }
    n->user_id = uid;
    n->items = NULL;
    n->total = 0;
    n->next = NULL;
    return n;
}

/* search or establish user Node */
UserNode* find_or_create_user(int uid) {
    UserNode **cur = &users_head;
    
    // find appropriate position（maintain user_id ascending）
    while (*cur && (*cur)->user_id < uid)
        cur = &(*cur)->next;
    
    // if find same user_id
    if (*cur && (*cur)->user_id == uid)
        return *cur;
    
    // establish new user Node and insertion
    UserNode *new_node = new_user(uid);
    new_node->next = *cur;
    *cur = new_node;
    return new_node;
}

/* find user Node */
UserNode* find_user(int uid) {
    UserNode *cur = users_head;
    while (cur && cur->user_id < uid)
        cur = cur->next;
    return (cur && cur->user_id == uid) ? cur : NULL;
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

/* find item Node */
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

/* free user list */
void free_users() {
    while (users_head) {
        UserNode *t = users_head;
        users_head = users_head->next;
        free_items(t->items);
        free(t);
    }
}

/* Commands */
void cmd_add(int uid, int iid, int cnt) {
    if (cnt <= 0) return;
    UserNode *user = find_or_create_user(uid);
    add_or_update(&user->items, iid, cnt);
    user->total += cnt;
}

void cmd_remove(int uid, int iid, int cnt) {
    if (cnt <= 0) return;
    UserNode *user = find_user(uid);
    if (!user) return;
    
    ItemNode *n = find_item(user->items, iid);
    if (!n) return;
    
    int before = n->count;
    int dec = (cnt > before) ? before : cnt;
    add_or_update(&user->items, iid, -dec);
    user->total -= dec;
    if (user->total < 0) user->total = 0;
}

void cmd_print(int uid) {
    UserNode *user = find_user(uid);
    if (!user) { puts(""); return; }
    
    ItemNode *p = user->items;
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
    UserNode *user1 = find_user(u1);
    UserNode *user2 = find_user(u2);
    UserNode *user3 = find_user(u3);
    
    long long t1 = user1 ? user1->total : 0;
    long long t2 = user2 ? user2->total : 0;
    long long t3 = user3 ? user3->total : 0;
    
    double s12 = 0.0, s13 = 0.0;

    if (t1 > 0 && t2 > 0)
        s12 = (double)dot(user1->items, user2->items) / (double)(t1 * t2);
    if (t1 > 0 && t3 > 0)
        s13 = (double)dot(user1->items, user3->items) / (double)(t1 * t3);

    return (s12 >= s13) ? u2 : u3;
}

/* main function */
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <version> <input.txt>\n", argv[0]);
        return 1;
    }

    int version = atoi(argv[1]);
    if (version != 2) {
        fprintf(stderr, "This is Version 2 implementation\n");
        return 1;
    }

    FILE *fp = fopen(argv[2], "r");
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
    free_users(); // free memory

    return 0;
}