#ifndef TABLE_HELPER_H
#define TABLE_HELPER_H

#include "parser.h"

void print_users_table(User *users, int count);
void print_items_table(Item *items, int count);
void print_receipts_table(Receipt *receipts, int count);
int get_int_len(int value);
void print_line(int *widths, int cols);

#endif