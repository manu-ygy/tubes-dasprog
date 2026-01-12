#include <stdio.h>
#include <string.h>
#include "lib/parser.h"
#include "lib/tabler.h"
#include "lib/data.h" 

#define BUFFER_SIZE 450000 // total buffer size
#define LINE_BUFFER_SIZE 1024 // max buffer size per line

int main() {
    static char buffer[BUFFER_SIZE];
    char current_line[LINE_BUFFER_SIZE];
    
    User db_users[MAX_MASTER_DATA];
    int user_count = 0;

    Item db_items[MAX_MASTER_DATA];
    int item_count = 0;

    Stock db_stocks[MAX_MASTER_DATA];
    int stock_count = 0;

    Receipt db_receipts[MAX_MASTER_DATA];
    int receipt_count = 0;

    int buffer_index = 0;
    int line_index = 0;

    printf("Sistem Memuat...\n");

    load_file("../data/users.csv", buffer);
    buffer_index = 0;
    while (buffer[buffer_index] != '\0') {
        line_index = 0;
        while (buffer[buffer_index] != '\n' && buffer[buffer_index] != '\r' && buffer[buffer_index] != '\0') {
            if (line_index < LINE_BUFFER_SIZE - 1) {
                current_line[line_index] = buffer[buffer_index];
                line_index++;
            }
            buffer_index++;
        }
        current_line[line_index] = '\0';
        
        while (buffer[buffer_index] == '\n' || buffer[buffer_index] == '\r') {
            buffer_index++;
        }
        
        if (line_index > 0) {
            parse_user(current_line, &db_users[user_count]);
            user_count++;
        }
    }

    load_file("../data/items.csv", buffer);
    buffer_index = 0;
    while (buffer[buffer_index] != '\0') {
        line_index = 0;
        while (buffer[buffer_index] != '\n' && buffer[buffer_index] != '\r' && buffer[buffer_index] != '\0') {
            if (line_index < LINE_BUFFER_SIZE - 1) {
                current_line[line_index] = buffer[buffer_index];
                line_index++;
            }
            buffer_index++;
        }
        current_line[line_index] = '\0';

        while (buffer[buffer_index] == '\n' || buffer[buffer_index] == '\r') {
            buffer_index++;
        }
        
        if (line_index > 0) {
            parse_item(current_line, &db_items[item_count]);
            item_count++;
        }
    }

    load_file("../data/stocks.csv", buffer);
    buffer_index = 0;
    while (buffer[buffer_index] != '\0') {
        line_index = 0;
        while (buffer[buffer_index] != '\n' && buffer[buffer_index] != '\r' && buffer[buffer_index] != '\0') {
            if (line_index < LINE_BUFFER_SIZE - 1) {
                current_line[line_index] = buffer[buffer_index];
                line_index++;
            }
            buffer_index++;
        }
        current_line[line_index] = '\0';

        while (buffer[buffer_index] == '\n' || buffer[buffer_index] == '\r') {
            buffer_index++;
        }
        
        if (line_index > 0) {
            parse_stock_relational(current_line, &db_stocks[stock_count], db_items, item_count);
            stock_count++;
        }
    }

    load_file("../data/receipts.csv", buffer);
    buffer_index = 0;
    while (buffer[buffer_index] != '\0') {
        line_index = 0;
        while (buffer[buffer_index] != '\n' && buffer[buffer_index] != '\r' && buffer[buffer_index] != '\0') {
            if (line_index < LINE_BUFFER_SIZE - 1) {
                current_line[line_index] = buffer[buffer_index];
                line_index++;
            }
            buffer_index++;
        }
        current_line[line_index] = '\0';

        while (buffer[buffer_index] == '\n' || buffer[buffer_index] == '\r') {
            buffer_index++;
        }
        
        if (line_index > 0) {
            parse_receipt_relational(current_line, &db_receipts[receipt_count], db_users, user_count, db_items, item_count);
            receipt_count++;
        }
    }

    printf("Database siap. \nDimuat: %d user, %d item, %d data stok, %d data belanja.\n", user_count, item_count, stock_count, receipt_count);
    
    int app_running = 1;

    // main loop
    while (app_running) {
        char input[666];

        printf("\nDBMS > ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) {
            continue;
        }

        int len = strlen(input);
        int last_char_idx = len - 1;
        while (last_char_idx >= 0 && input[last_char_idx] == ' ') {
            last_char_idx--;
        }

        if (last_char_idx < 0 || input[last_char_idx] != '&') {
            printf("[ERROR] Perintah tidak valid. Harus diakhiri '&'.\n");
        } else {
            int char_index = 0;
            int word_index = 0;
            int word_count = 0;
            int is_parsing = 1;
            
            int cmd_type = -1; 
            int table_type = -1;

            char temp_word[66];
            
            // args[0] = COMMAND, args[1] = TABLE, args[2..] = arguments
            char args[10][100]; 

            while (is_parsing) {
                char c = input[char_index];
                
                if (c == ' ' || c == '&' || c == '\0') {
                    if (word_index > 0) {
                        temp_word[word_index] = '\0'; 
                        
                        // store to array
                        if (word_count < 10) {
                            strcpy(args[word_count], temp_word);
                        }

                        if (word_count == 0) {
                            if (strcmp(temp_word, "SELECT") == 0) {
                                cmd_type = 0;
                            } else if (strcmp(temp_word, "INSERT") == 0) {
                                cmd_type = 1;
                            } else if (strcmp(temp_word, "UPDATE") == 0) {
                                cmd_type = 2;
                            } else if (strcmp(temp_word, "DELETE") == 0) {
                                cmd_type = 3;
                            } else if (strcmp(temp_word, "EXIT") == 0) {
                                cmd_type = 99;
                            } else {
                                printf("[ERROR] Perintah '%s' tidak dikenali.\n", temp_word);
                                is_parsing = 0;
                            }
                        } else if (word_count == 1) {
                            if (strcmp(temp_word, "user") == 0) {
                                table_type = 0;
                            } else if (strcmp(temp_word, "item") == 0) {
                                table_type = 1;
                            } else if (strcmp(temp_word, "receipt") == 0) {
                                table_type = 2;
                            } else {
                                printf("[ERROR] Tabel '%s' tidak valid.\n", temp_word);
                                is_parsing = 0;
                            }
                        }

                        word_index = 0;
                        word_count++;
                    }

                    if (c == '&' || c == '\0') {
                        is_parsing = 0;
                    }
                } else {
                    if (word_index < 65) {
                        temp_word[word_index] = c;
                        word_index++;
                    }
                }
                char_index++;
            }

            if (cmd_type == 99) {
                printf("Terima kasih!\n");
                app_running = 0;

            } else if (cmd_type == 0) { // SELECT
                switch (table_type) {
                    case 0:
                        print_users_table(db_users, user_count);
                        break;
                    case 1:
                        print_items_table(db_items, item_count);
                        break;
                    case 2:
                        print_receipts_table(db_receipts, receipt_count);
                        break;
                    default:
                        if (word_count > 0 && is_parsing == 0 && cmd_type != -1) {
                            printf("[INFO] Harap tentukan nama tabel.\n");
                        }
                        break;
                }
            } else if (cmd_type == 1) { // INSERT
                int status = 0;
                if (table_type == 0) { // user
                    if (word_count < 6) {
                        printf("[INFO] Penggunaan: INSERT user [id] [name] [addr] [phone] &\n");
                    } else {
                        status = insert_user(db_users, &user_count, args[2], args[3], args[4], args[5]);
                    }
                } else if (table_type == 1) { // item
                    if (word_count < 6) {
                        printf("[INFO] Penggunaan: INSERT item [id] [name] [desc] [price] &\n");
                    } else {
                        status = insert_item(db_items, &item_count, args[2], args[3], args[4], args[5]);
                    }
                } else if (table_type == 2) { // receipt
                    if (word_count < 5) {
                        printf("[INFO] Penggunaan: INSERT receipt [id] [uid] [items] &\n");
                    } else {
                        status = insert_receipt(db_receipts, &receipt_count, db_stocks, stock_count, db_users, user_count, db_items, item_count, args[2], args[3], args[4]);
                    }
                }

                if (status == 1) {
                    printf("[SUKSES] Data berhasil ditambahkan.\n");
                } else if (status < 0) {
                    printf("[ERROR] Gagal menambahkan data (Kode: %d).\n", status);
                }

            } else if (cmd_type == 2) { // UPDATE
                int status = 0;
                if (table_type == 0) { // user
                    if (word_count < 6) {
                        printf("[INFO] Penggunaan: UPDATE user [id] [name] [addr] [phone] &\n");
                    } else {
                        status = update_user(db_users, user_count, args[2], args[3], args[4], args[5]);
                    }
                } else if (table_type == 2) { // receipt
                    // Format: UPDATE receipt [id] [user_id/-] [items/-]
                    if (word_count < 5) {
                        printf("[INFO] Penggunaan: UPDATE receipt [id] [user_id/-] [item_ids/-] &\n");
                    } else {
                        status = update_receipt(db_receipts, receipt_count, db_stocks, &stock_count, db_users, user_count, db_items, item_count, args[2], args[3], args[4]);
                    }
                } else {
                    printf("[ERROR] Pembaruan tidak didukung untuk tabel ini.\n");
                }

                // FIX: Menangani kode return negatif dari update_receipt
                if (status == 1) {
                    printf("[SUKSES] Data berhasil diperbarui.\n");
                } else if (status == 0) {
                    printf("[ERROR] ID tidak ditemukan.\n");
                } else if (status == -2) {
                    printf("[ERROR] ID User baru tidak valid.\n");
                } else if (status == -3) {
                    printf("[ERROR] Salah satu ID Item baru tidak valid.\n");
                } else if (status == -4) {
                    printf("[ERROR] Stok tidak mencukupi untuk pembaruan.\n");
                } else if (status == -5) {
                    printf("[ERROR] Memori penuh (Gagal restock item lama).\n");
                }

            } else if (cmd_type == 3) { // DELETE
                int status = 0;
                if (word_count < 3) {
                    printf("[INFO] Penggunaan: DELETE [table] [id] &\n");
                } else {
                    if (table_type == 0) {
                        status = delete_user(db_users, &user_count, args[2]);
                    } else if (table_type == 1) {
                        status = delete_item(db_items, &item_count, args[2]);
                    } else if (table_type == 2) {
                        status = delete_receipt(db_receipts, &receipt_count, args[2]);
                    }
                    
                    if (status == 1) {
                        printf("[SUKSES] Data berhasil dihapus.\n");
                    } else {
                        printf("[ERROR] ID tidak ditemukan.\n");
                    }
                }
            }
        }
    }

    return 0;
}