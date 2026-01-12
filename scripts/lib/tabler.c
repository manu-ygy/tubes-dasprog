#include <stdio.h>
#include <string.h>
#include "parser.h"

int get_int_len(int value) {
    char buffer[50];
    return snprintf(buffer, 50, "%d", value);
}

void print_line(int *widths, int cols) {
    printf("+");
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < widths[i] + 2; j++) {
            printf("-");
        }
        printf("+");
    }
    printf("\n");
}

void print_users_table(User *users, int count) {
    if (count == 0) {
        printf("Tidak ada data.\n");
        return;
    }

    int w_id = strlen("ID");
    int w_name = strlen("Nama");
    int w_addr = strlen("Alamat");
    int w_phone = strlen("No. Telp");

    // count length
    for (int i = 0; i < count; i++) {
        int len_id = strlen(users[i].id);
        int len_name = strlen(users[i].name);
        int len_addr = strlen(users[i].address);
        int len_phone = strlen(users[i].phone);

        if (len_id > w_id) {
            w_id = len_id;
        }
        if (len_name > w_name) {
            w_name = len_name;
        }
        if (len_addr > w_addr) {
            w_addr = len_addr;
        }
        if (len_phone > w_phone) {
            w_phone = len_phone;
        }
    }

    int widths[] = {w_id, w_name, w_addr, w_phone};

    printf("\n=== DATA USER (%d baris) ===\n", count);
    print_line(widths, 4);
    
    // header
    printf("| %-*s | %-*s | %-*s | %-*s |\n", w_id, "ID", w_name, "Nama", w_addr, "Alamat", w_phone, "No. Telp");
    
    print_line(widths, 4);

    // row
    for (int i = 0; i < count; i++) {
        printf("| %-*s | %-*s | %-*s | %-*s |\n", w_id, users[i].id, w_name, users[i].name, w_addr, users[i].address, w_phone, users[i].phone);
    }
    print_line(widths, 4);
}

void print_items_table(Item *items, int count) {
    if (count == 0) {
        printf("Tidak ada data.\n");
        return;
    }

    int w_id = strlen("ID");
    int w_name = strlen("Nama");
    int w_desc = strlen("Deskripsi");
    int w_price = strlen("Harga");

    // count length
    for (int i = 0; i < count; i++) {
        if (strlen(items[i].id) > w_id) {
            w_id = strlen(items[i].id);
        }
        if (strlen(items[i].name) > w_name) {
            w_name = strlen(items[i].name);
        }
        if (strlen(items[i].description) > w_desc) {
            w_desc = strlen(items[i].description);
        }
        
        int price_len = get_int_len(items[i].price);
        if (price_len > w_price) {
            w_price = price_len;
        }
    }

    int widths[] = {w_id, w_name, w_desc, w_price};

    printf("\n=== DATA ITEM (%d baris) ===\n", count);
    print_line(widths, 4);
    
    printf("| %-*s | %-*s | %-*s | %-*s |\n", w_id, "ID", w_name, "Nama", w_desc, "Deskripsi", w_price, "Harga");
    
    print_line(widths, 4);

    for (int i = 0; i < count; i++) {
        printf("| %-*s | %-*s | %-*s | %*d |\n", w_id, items[i].id, w_name, items[i].name, w_desc, items[i].description, w_price, items[i].price);
    }
    print_line(widths, 4);
}

void print_receipts_table(Receipt *receipts, int count) {
    if (count == 0) {
        printf("No data.\n");
        return;
    }

    int w_id = strlen("ID");
    int w_cust = strlen("Nama User");
    int w_item = strlen("Nama Item");
    int w_price = strlen("Harga");

    // count length
    for (int i = 0; i < count; i++) {
        if (strlen(receipts[i].id) > w_id) {
            w_id = strlen(receipts[i].id);
        }
        if (strlen(receipts[i].user.name) > w_cust) {
            w_cust = strlen(receipts[i].user.name);
        }

        // find longest item
        for (int j = 0; j < receipts[i].item_count; j++) {
             if (strlen(receipts[i].items[j].name) > w_item) {
                 w_item = strlen(receipts[i].items[j].name);
             }
             
             int p_len = get_int_len(receipts[i].items[j].price);
             if (p_len > w_price) {
                 w_price = p_len;
             }
        }
    }
    
    // width item name + width price + padding + arrow "-> " (3 chars) + "Rp" (2 chars)
    int widths[] = {w_id, w_cust, w_item, w_price};

    printf("\n=== DATA RECEIPTS (%d baris) ===\n", count);
    
    // print nested
    printf("+");
    for (int k = 0; k < w_id + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_cust + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_item + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_price + 4; k++) {
        printf("-"); // padding
    }
    printf("+\n");

    printf("| %-*s | %-*s | %-*s | %-*s |\n", w_id, "ID", w_cust, "Nama User", w_item, "Nama Item", w_price + 2, "Harga");

    printf("+");
    for (int k = 0; k < w_id + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_cust + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_item + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_price + 4; k++) {
        printf("-");
    }
    printf("+\n");

    for (int i = 0; i < count; i++) {
        // id + Nama Pelanggan
        printf("| %-*s | %-*s | ", w_id, receipts[i].id, w_cust, receipts[i].user.name);
        
        // the first item
        if (receipts[i].item_count > 0) {
            printf("%-*s | Rp%*d |\n", w_item, receipts[i].items[0].name, w_price, receipts[i].items[0].price);
        } else {
            printf("%-*s | %-*s |\n", w_item, "-", w_price + 2, "-");
        }

        // the rest of items
        for (int j = 1; j < receipts[i].item_count; j++) {
            printf("| %-*s | %-*s | %-*s | Rp%*d |\n", w_id, "", w_cust, "", w_item, receipts[i].items[j].name, w_price, receipts[i].items[j].price);
        }
        
        // separating line
        if (i < count - 1) {
            printf("+");
            for (int k = 0; k < w_id + 2; k++) {
                printf("-");
            }
            printf("+");
            for (int k = 0; k < w_cust + 2; k++) {
                printf("-");
            }
            printf("+");
            for (int k = 0; k < w_item + 2; k++) {
                printf("-");
            }
            printf("+");
            for (int k = 0; k < w_price + 4; k++) {
                printf("-");
            }
            printf("+\n");
        }
    }
    
    printf("+");
    for (int k = 0; k < w_id + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_cust + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_item + 2; k++) {
        printf("-");
    }
    printf("+");
    for (int k = 0; k < w_price + 4; k++) {
        printf("-");
    }
    printf("+\n");
}