#include <stdio.h>
#include <string.h>
#include "parser.h"

// local helpers
void copy_string(char *destination, char *source) {
    int index = 0;
    while (source[index] != '\0' && index < MAX_STR - 1) {
        destination[index] = source[index];
        index++;
    }
    destination[index] = '\0';
}

int str_to_int(char *string_input) {
    int result = 0;
    int index = 0;
    while (string_input[index] != '\0') {
        if (string_input[index] >= '0' && string_input[index] <= '9') {
            int digit = string_input[index] - '0';
            result = result * 10 + digit;
        }
        index++;
    }
    return result;
}

void load_file(char *filename, char *buffer) {
    FILE *file_stream = fopen(filename, "r");
    if (file_stream == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t length = fread(buffer, 1, 450000, file_stream);
    buffer[length] = '\0';
    fclose(file_stream);
}

// data lookup shortcut
Item* find_item_by_id(char *id, Item *master_items, int total_items) {
    for (int i = 0; i < total_items; i++) {
        if (strcmp(master_items[i].id, id) == 0) {
            return &master_items[i];
        }
    }

    return NULL;
}

User* find_user_by_id(char *id, User *master_users, int total_users) {
    for (int i = 0; i < total_users; i++) {
        if (strcmp(master_users[i].id, id) == 0) {
            return &master_users[i];
        }
    }

    return NULL;
}

// parsing function
void parse_user(char *line, User *user) {
    int line_index = 0;
    int column_index = 0;
    int buffer_index = 0;
    int is_parsing = 1;
    char temp_buffer[MAX_STR];

    while (is_parsing) {
        char current_char = line[line_index];
        int is_delimiter = (current_char == ',' || current_char == '\n' || current_char == '\r' || current_char == '\0');

        // moving data into their respective fields in the struct
        if (is_delimiter) {
            temp_buffer[buffer_index] = '\0';
            switch (column_index) {
                case 0: // id
                    copy_string((*user).id, temp_buffer);
                    break;
                case 1: // name
                    copy_string((*user).name, temp_buffer);
                    break;
                case 2: // address
                    copy_string((*user).address, temp_buffer);
                    break;
                case 3: // phone number
                    copy_string((*user).phone, temp_buffer);
                    break;
            }
            column_index++;
            buffer_index = 0;

            if (current_char == '\0' || current_char == '\n' || current_char == '\r') {
                is_parsing = 0;
            }
        } else {
            // saving data into temp var
            if (buffer_index < MAX_STR - 1) {
                temp_buffer[buffer_index] = current_char;
                buffer_index++;
            }
        }
        line_index++;
    }
}

void parse_item(char *line, Item *item) {
    int line_index = 0;
    int column_index = 0;
    int buffer_index = 0;
    int is_parsing = 1;
    char temp_buffer[MAX_STR];

    while (is_parsing) {
        char current_char = line[line_index];
        int is_delimiter = (current_char == ',' || current_char == '\n' || current_char == '\r' || current_char == '\0');

        // moving data into their respective fields in the struct
        if (is_delimiter) {
            temp_buffer[buffer_index] = '\0';
            switch (column_index) {
                case 0: // id
                    copy_string((*item).id, temp_buffer);
                    break;
                case 1: // name 
                    copy_string((*item).name, temp_buffer);
                    break;
                case 2: // description
                    copy_string((*item).description, temp_buffer);
                    break;
                case 3: // item price
                    (*item).price = str_to_int(temp_buffer);
                    break;
            }
            column_index++;
            buffer_index = 0;

            if (current_char == '\0' || current_char == '\n' || current_char == '\r') {
                is_parsing = 0;
            }
        } else {
            // saving data into temp var
            if (buffer_index < MAX_STR - 1) {
                temp_buffer[buffer_index] = current_char;
                buffer_index++;
            }
        }
        line_index++;
    }
}

void parse_stock_relational(char *line, Stock *stock, Item *master_items, int total_items) {
    int line_index = 0;
    int column_index = 0;
    int buffer_index = 0;
    int is_parsing = 1;

    char temp_buffer[MAX_STR];
    char item_id_reference[MAX_STR];

    while (is_parsing) {
        char current_char = line[line_index];

        if (current_char == ',' || current_char == '\n' || current_char == '\r' || current_char == '\0') {
            temp_buffer[buffer_index] = '\0';
            
            // moving data into their respective fields in the struct
            switch (column_index) {
                case 0: // id
                    copy_string((*stock).id, temp_buffer);
                    break;
                case 1: // inputted date (DD-MM-YYYY)
                    copy_string((*stock).inputDate, temp_buffer);
                    break;
                case 2: // stock numbers
                    (*stock).count = str_to_int(temp_buffer);
                    break;
                case 3: // item's id
                    copy_string(item_id_reference, temp_buffer);
                    break;
            }
            column_index++;
            buffer_index = 0;

            if (current_char == '\0' || current_char == '\n' || current_char == '\r') {
                is_parsing = 0;
            }
        } else {
            // saving data into temp var
            if (buffer_index < MAX_STR - 1) {
                temp_buffer[buffer_index] = current_char;
                buffer_index++;
            }
        }
        line_index++;
    }

    Item *found_item = find_item_by_id(item_id_reference, master_items, total_items);
    if (found_item != NULL) {
        (*stock).item = *found_item;
    } else {
        copy_string((*stock).item.name, "Unknown Item");
        (*stock).item.price = 0;
    }
}

void parse_receipt_relational(char *line, Receipt *receipt, User *master_users, int total_users, Item *master_items, int total_items) {
    int line_index = 0;
    int column_index = 0;
    int buffer_index = 0;
    int is_parsing = 1;
    char temp_buffer[MAX_STR];
    char user_id_reference[MAX_STR];
    char raw_items_pipe_string[MAX_STR * 5];

    (*receipt).item_count = 0;

    while (is_parsing) {
        char current_char = line[line_index];

        if (current_char == ',' || current_char == '\n' || current_char == '\r' || current_char == '\0') {
            temp_buffer[buffer_index] = '\0';
            
            // moving data into their respective fields in the struct
            switch (column_index) {
                case 0: // id
                    copy_string((*receipt).id, temp_buffer);
                    break;
                case 1: // user's id 
                    copy_string(user_id_reference, temp_buffer);
                    break;
                case 2: // raw items data that would be mapped
                    copy_string(raw_items_pipe_string, temp_buffer);
                    break;
            }
            column_index++;
            buffer_index = 0;

            if (current_char == '\0' || current_char == '\n' || current_char == '\r') {
                is_parsing = 0;
            }
        } else {
            // saving data into temp var
            if (buffer_index < MAX_STR - 1) {
                temp_buffer[buffer_index] = current_char;
                buffer_index++;
            }
        }
        line_index++;
    }

    User *found_user = find_user_by_id(user_id_reference, master_users, total_users);
    if (found_user != NULL) {
        (*receipt).user = *found_user;
    } else {
        copy_string((*receipt).user.name, "Pengguna Tidak Terdaftar"); // if user's id is invalid
    }

    int pipe_string_index = 0;
    int temp_id_index = 0;
    int is_processing_pipes = 1;
    char temp_item_id[MAX_STR];

    // parsing item ids. item ids is separated by a pipe (|)
    while (is_processing_pipes) {
        char current_char = raw_items_pipe_string[pipe_string_index];

        if (current_char == '|' || current_char == '\0') {
            temp_item_id[temp_id_index] = '\0';

            Item *found_item = find_item_by_id(temp_item_id, master_items, total_items); // check if item exist
            if (found_item != NULL && (*receipt).item_count < MAX_ITEMS) {
                // add item into the receipt, while checking
                (*receipt).items[(*receipt).item_count] = *found_item;
                (*receipt).item_count++;
            }

            // resetting item rows
            temp_id_index = 0;
            if (current_char == '\0') {
                is_processing_pipes = 0;
            }
        } else {
            // storing parsed item data
            if (temp_id_index < MAX_STR - 1) {
                temp_item_id[temp_id_index] = current_char;
                temp_id_index++;
            }
        }
        pipe_string_index++;
    }
}