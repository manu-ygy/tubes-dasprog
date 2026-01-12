#ifndef PARSER_H
#define PARSER_H

#define MAX_STR 128 // max strlen
#define MAX_ITEMS 32 // max item per transaction
#define MAX_MASTER_DATA 128 // max item in mem

typedef struct {
    char id[MAX_STR];
    char name[MAX_STR];
    char address[MAX_STR];
    char phone[MAX_STR];
} User;

typedef struct {
    char id[MAX_STR];
    char name[MAX_STR];
    char description[MAX_STR];
    int price;
} Item;

typedef struct {
    char id[MAX_STR];
    char inputDate[MAX_STR];
    Item item;
    int count;
} Stock;

typedef struct {
    char id[MAX_STR];
    User user;
    Item items[MAX_ITEMS];
    int item_count;
} Receipt;

void load_file(char *filename, char *buffer);
void copy_string(char *dest, char *src);
int str_to_int(char *str);
Item* find_item_by_id(char *id, Item *master_items, int total_items);
User* find_user_by_id(char *id, User *master_users, int total_users);

void parse_user(char *line, User *u);
void parse_item(char *line, Item *i);

void parse_stock_relational(char *line, Stock *s, Item *master_items, int total_items);
void parse_receipt_relational(char *line, Receipt *r, User *master_users, int total_users, Item *master_items, int total_items);

#endif