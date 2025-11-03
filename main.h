//
// Created by b.marchand on 03/11/2025.
//

#ifndef WCOMPRESS_MAIN_H
#define WCOMPRESS_MAIN_H

typedef struct Node {
    int freq;
    char chr;               // Uniquement si char
    char is_leaf;           // 1 si char, 0 si noeud interne
    char *code;
    struct Node *left;
    struct Node *right;
} Node;

int huffman_compress(const char str[]);

Node* get_letters_frequency(const char str[], int *len_tree);

int count_chr(const char chr, const char str[]);

char is_char_in_tree(const char chr, const Node tree[], const int len_tree);

void print_tree(const Node tree[], const int len_tree);

void sort_queue(Node *queue[], int len_queue);

Node** copy_tree(Node tree[], int *len_tree, int *len_queue);

void create_new_node(Node *tree[], Node **queue[], int *len_tree, int *len_queue);

void set_code(Node *node, char acc[], int len);

void print_compress(Node tree[], int len_tree, int unique_letter, char str[]);

#endif //WCOMPRESS_MAIN_H