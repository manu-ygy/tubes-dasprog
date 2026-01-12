#include <stdio.h>
#include <string.h>
#include "data.h"

// helpers
int str_to_int_val(char *str) {
    int res = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] >= '0' && str[i] <= '9') {
            res = res * 10 + (str[i] - '0');
        }
        i++;
    }
    return res;
}

void save_users(User *users, int count) {
    // open file write mode
    FILE *file = fopen("../data/users.csv", "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s,%s\n", users[i].id, users[i].name, users[i].address, users[i].phone);
    }
    fclose(file);
}

void save_items(Item *items, int count) {
    FILE *file = fopen("../data/items.csv", "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%s,%d\n", items[i].id, items[i].name, items[i].description, items[i].price);
    }
    fclose(file);
}

void save_stocks(Stock *stocks, int count) {
    FILE *file = fopen("../data/stocks.csv", "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d,%s\n", stocks[i].id, stocks[i].inputDate, stocks[i].count, stocks[i].item.id);
    }
    fclose(file);
}

void save_receipts(Receipt *receipts, int count) {
    FILE *file = fopen("../data/receipts.csv", "w");
    if (file == NULL) {
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,", receipts[i].id, receipts[i].user.id);
        
        // reconstruct pipe separated items
        for (int j = 0; j < receipts[i].item_count; j++) {
            fprintf(file, "%s", receipts[i].items[j].id);
            if (j < receipts[i].item_count - 1) {
                fprintf(file, "|");
            }
        }
        fprintf(file, "\n");
    }
    fclose(file);
}

int insert_user(User *users, int *count, char *id, char *name, char *addr, char *phone) {
    // check memory capacity
    if (*count >= MAX_MASTER_DATA) {
        return 0;
    }
    
    // check duplicate id
    for (int i = 0; i < *count; i++) {
        if (strcmp(users[i].id, id) == 0) {
            return -1;
        }
    }

    int idx = *count;
    strcpy(users[idx].id, id);
    strcpy(users[idx].name, name);
    strcpy(users[idx].address, addr);
    strcpy(users[idx].phone, phone);
    
    *count = *count + 1;
    
    // persist to file
    save_users(users, *count);
    return 1;
}

int update_user(User *users, int count, char *id, char *name, char *addr, char *phone) {
    for (int i = 0; i < count; i++) {
        if (strcmp(users[i].id, id) == 0) {
            // update field if value is not dash
            if (strcmp(name, "-") != 0) strcpy(users[i].name, name);
            if (strcmp(addr, "-") != 0) strcpy(users[i].address, addr);
            if (strcmp(phone, "-") != 0) strcpy(users[i].phone, phone);
            
            save_users(users, count);
            return 1;
        }
    }
    return 0;
}

int delete_user(User *users, int *count, char *id) {
    int found_idx = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(users[i].id, id) == 0) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        return 0;
    }

    // shift array elements left
    for (int i = found_idx; i < *count - 1; i++) {
        users[i] = users[i+1];
    }

    *count = *count - 1;
    save_users(users, *count);
    return 1;
}

int insert_item(Item *items, int *count, char *id, char *name, char *desc, char *price_str) {
    if (*count >= MAX_MASTER_DATA) {
        return 0;
    }

    for (int i = 0; i < *count; i++) {
        if (strcmp(items[i].id, id) == 0) {
            return -1;
        }
    }

    int idx = *count;
    strcpy(items[idx].id, id);
    strcpy(items[idx].name, name);
    strcpy(items[idx].description, desc);
    items[idx].price = str_to_int_val(price_str);

    *count = *count + 1;
    save_items(items, *count);
    return 1;
}

int update_item(Item *items, int count, char *id, char *name, char *desc, char *price_str) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].id, id) == 0) {
            if (strcmp(name, "-") != 0) strcpy(items[i].name, name);
            if (strcmp(desc, "-") != 0) strcpy(items[i].description, desc);
            if (strcmp(price_str, "-") != 0) items[i].price = str_to_int_val(price_str);

            save_items(items, count);
            return 1;
        }
    }
    return 0;
}

int delete_item(Item *items, int *count, char *id) {
    int found_idx = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(items[i].id, id) == 0) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        return 0;
    }

    for (int i = found_idx; i < *count - 1; i++) {
        items[i] = items[i+1];
    }

    *count = *count - 1;
    save_items(items, *count);
    return 1;
}

int add_item_stock(Stock *stocks, int *stock_count, Item *master_items, int item_count, char *stock_id, char *date, char *item_id, int qty) {
    if (*stock_count >= MAX_MASTER_DATA) {
        return 0;
    }

    // validate item existence
    Item *found_item = find_item_by_id(item_id, master_items, item_count);
    if (found_item == NULL) {
        return -1;
    }

    // create new schema entry
    int idx = *stock_count;
    strcpy(stocks[idx].id, stock_id);
    strcpy(stocks[idx].inputDate, date);
    stocks[idx].count = qty;
    
    // dereference pointer to copy value
    stocks[idx].item = *found_item; 

    *stock_count = *stock_count + 1;
    
    save_stocks(stocks, *stock_count);
    return 1;
}

int reduce_stock_fifo(Stock *stocks, int stock_count, char *item_id, int qty_needed) {
    int qty_remaining_to_cut = qty_needed;
    int total_available = 0;

    // calculate total availability
    for (int i = 0; i < stock_count; i++) {
        if (strcmp(stocks[i].item.id, item_id) == 0) {
            total_available = total_available + stocks[i].count;
        }
    }

    if (total_available < qty_needed) {
        return -1;
    }

    // fifo loop from oldest entry
    for (int i = 0; i < stock_count; i++) {
        if (qty_remaining_to_cut <= 0) {
            break;
        }

        if (strcmp(stocks[i].item.id, item_id) == 0 && stocks[i].count > 0) {
            if (stocks[i].count >= qty_remaining_to_cut) {
                // current batch is enough
                stocks[i].count = stocks[i].count - qty_remaining_to_cut;
                qty_remaining_to_cut = 0;
            } else {
                // deplete current batch and move to next
                qty_remaining_to_cut = qty_remaining_to_cut - stocks[i].count;
                stocks[i].count = 0;
            }
        }
    }

    save_stocks(stocks, stock_count);
    return 1;
}

int insert_receipt(Receipt *receipts, int *r_count, Stock *stocks, int s_count, User *users, int u_count, Item *items, int i_count, char *id, char *user_id, char *raw_items) {
    if (*r_count >= MAX_MASTER_DATA) {
        return 0;
    }

    User *found_user = find_user_by_id(user_id, users, u_count);
    if (found_user == NULL) {
        return -2;
    }

    // temporary storage for item validation
    char item_ids_to_buy[MAX_ITEMS][MAX_STR];
    int buy_count = 0;

    int k = 0;
    int buf_idx = 0;
    char temp_id[MAX_STR];
    
    // parse pipe separated string
    int parsing = 1;
    while(parsing) {
        char c = raw_items[k];
        if (c == '|' || c == '\0') {
            temp_id[buf_idx] = '\0';
            
            Item *itm = find_item_by_id(temp_id, items, i_count);
            if (itm == NULL) {
                return -3;
            }

            strcpy(item_ids_to_buy[buy_count], temp_id);
            buy_count++;

            buf_idx = 0;
            if (c == '\0') {
                parsing = 0;
            }
        } else {
            temp_id[buf_idx++] = c;
        }
        k++;
    }

    // process stock reduction for each item
    for (int i = 0; i < buy_count; i++) {
        int status = reduce_stock_fifo(stocks, s_count, item_ids_to_buy[i], 1);
        if (status == -1) {
            return -4; 
        }
    }

    int idx = *r_count;
    strcpy(receipts[idx].id, id);
    receipts[idx].user = *found_user;
    receipts[idx].item_count = 0;

    // populate receipt items
    for (int i = 0; i < buy_count; i++) {
        Item *itm = find_item_by_id(item_ids_to_buy[i], items, i_count);
        receipts[idx].items[receipts[idx].item_count] = *itm;
        receipts[idx].item_count++;
    }

    *r_count = *r_count + 1;
    save_receipts(receipts, *r_count);
    return 1;
}

int update_receipt(Receipt *receipts, int count, Stock *stocks, int *s_count, User *users, int u_count, Item *items, int i_count, char *id, char *new_user_id, char *new_raw_items) {
    int found_idx = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(receipts[i].id, id) == 0) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        return 0;
    }

    // update user if requested
    if (strcmp(new_user_id, "-") != 0) {
        User *found_user = find_user_by_id(new_user_id, users, u_count);
        if (found_user == NULL) {
            return -2;
        }
        receipts[found_idx].user = *found_user;
    }

    // update items if requested
    if (strcmp(new_raw_items, "-") != 0) {
        char item_ids_to_buy[MAX_ITEMS][MAX_STR];
        int buy_count = 0;
        int k = 0;
        int buf_idx = 0;
        char temp_id[MAX_STR];
        int parsing = 1;

        // parse new items string
        while (parsing) {
            char c = new_raw_items[k];
            if (c == '|' || c == '\0') {
                temp_id[buf_idx] = '\0';
                Item *itm = find_item_by_id(temp_id, items, i_count);
                if (itm == NULL) {
                    return -3;
                }
                strcpy(item_ids_to_buy[buy_count], temp_id);
                buy_count++;
                buf_idx = 0;
                if (c == '\0') {
                    parsing = 0;
                }
            } else {
                temp_id[buf_idx++] = c;
            }
            k++;
        }

        // create stock snapshot for transaction safety
        Stock temp_stocks[MAX_MASTER_DATA];
        int temp_s_count = *s_count;
        for (int i = 0; i < temp_s_count; i++) {
            temp_stocks[i] = stocks[i];
        }

        // restock old items (create new stock entries)
        for (int i = 0; i < receipts[found_idx].item_count; i++) {
            if (temp_s_count >= MAX_MASTER_DATA) {
                return -5;
            }
            int s_idx = temp_s_count;
            char ret_id[50];
            sprintf(ret_id, "RET-%d", s_idx);
            
            strcpy(temp_stocks[s_idx].id, ret_id);
            strcpy(temp_stocks[s_idx].inputDate, "RETURN");
            temp_stocks[s_idx].count = 1;
            temp_stocks[s_idx].item = receipts[found_idx].items[i];
            
            temp_s_count++;
        }

        // deduct new items using fifo
        for (int i = 0; i < buy_count; i++) {
            int status = reduce_stock_fifo(temp_stocks, temp_s_count, item_ids_to_buy[i], 1);
            if (status == -1) {
                return -4;
            }
        }

        // commit stock changes
        *s_count = temp_s_count;
        for (int i = 0; i < temp_s_count; i++) {
            stocks[i] = temp_stocks[i];
        }
        save_stocks(stocks, *s_count);

        // commit receipt changes
        receipts[found_idx].item_count = 0;
        for (int i = 0; i < buy_count; i++) {
            Item *itm = find_item_by_id(item_ids_to_buy[i], items, i_count);
            receipts[found_idx].items[receipts[found_idx].item_count] = *itm;
            receipts[found_idx].item_count++;
        }
    }

    save_receipts(receipts, count);
    return 1;
}

int delete_receipt(Receipt *receipts, int *count, char *id) {
    int found_idx = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(receipts[i].id, id) == 0) {
            found_idx = i;
            break;
        }
    }

    if (found_idx == -1) {
        return 0;
    }

    for (int i = found_idx; i < *count - 1; i++) {
        receipts[i] = receipts[i+1];
    }

    *count = *count - 1;
    save_receipts(receipts, *count);
    return 1;
}