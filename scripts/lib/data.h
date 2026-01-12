#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include "parser.h"

void save_users(User *users, int count);
void save_items(Item *items, int count);
void save_stocks(Stock *stocks, int count);
void save_receipts(Receipt *receipts, int count);

int insert_user(User *users, int *count, char *id, char *name, char *addr, char *phone);
int update_user(User *users, int count, char *id, char *name, char *addr, char *phone);
int delete_user(User *users, int *count, char *id);

int insert_item(Item *items, int *count, char *id, char *name, char *desc, char *price_str);
int update_item(Item *items, int count, char *id, char *name, char *desc, char *price_str);
int delete_item(Item *items, int *count, char *id);

int add_item_stock(Stock *stocks, int *stock_count, Item *master_items, int item_count, char *stock_id, char *date, char *item_id, int qty);
int reduce_stock_fifo(Stock *stocks, int stock_count, char *item_id, int qty_needed);

int insert_receipt(Receipt *receipts, int *r_count, Stock *stocks, int s_count, User *users, int u_count, Item *items, int i_count, char *id, char *user_id, char *raw_items);
int update_receipt(Receipt *receipts, int count, Stock *stocks, int *s_count, User *users, int u_count, Item *items, int i_count, char *id, char *new_user_id, char *new_raw_items);
int delete_receipt(Receipt *receipts, int *count, char *id);

#endif