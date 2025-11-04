//
// Created by b.marchand on 03/11/2025.
//

#ifndef WCOMPRESS_MAIN_H
#define WCOMPRESS_MAIN_H

#include <stddef.h>

typedef struct Node {
    int freq;
    char chr;               // Uniquement si char
    char is_leaf;           // 1 si char, 0 si noeud interne
    char *code;
    struct Node *left;
    struct Node *right;
} Node;

// Retourne 0 en cas de succès, -1 en cas d'erreur
int huffman_compress(const char str[]);

Node* get_letters_frequency(const char str[], int *len_tree);

int count_chr(char chr, const char str[], size_t str_len);

char is_char_in_tree(char chr, const Node tree[], int len_tree);

void print_tree(const Node tree[], int len_tree);

void sort_queue(Node *queue[], int len_queue);

Node** copy_tree(Node tree[], const int *len_tree, int *len_queue);

void create_new_node(Node *tree[], Node **queue[], int *len_tree, int *len_queue);

void set_code(Node *root, char acc[], int len);

void get_compress(const Node tree[], int len_tree, const char str[], char compressed_str[], size_t str_len);

void decode(const Node tree[], int len_tree, const char compressed_str[], char decompressed_str[]);

void free_tree_codes(Node *tree, int len_tree);

#endif //WCOMPRESS_MAIN_H