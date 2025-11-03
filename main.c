#include <stdio.h>
#include "main.h"

#include <stdlib.h>
#include <string.h>

int main(void) {
    char str[] = "test";
    huffman_compress(str);
    return 0;
}

int huffman_compress(const char str[]) {
    Node *tree = NULL;
    Node **queue = NULL;
    int len_tree = 0;
    int len_queue = 0;

    tree = get_letters_frequency(str, &len_tree);
    int unique_letter = len_tree;
    queue = copy_tree(tree, &len_tree, &len_queue);
    sort_queue(queue, len_tree);

    while (len_queue > 1) {
        create_new_node(&tree, &queue, &len_tree, &len_queue);
    }

    Node *root = &tree[len_tree - 1];
    char acc[unique_letter-1];
    set_code(root, acc, 0);

    print_compress(tree, len_tree, unique_letter, str);

    free(tree);
    free(queue);

    return 0;
}

Node* get_letters_frequency(const char str[], int *len_tree) {
    Node *letters = NULL;

    if (strlen(str) < 0) {
        exit(1);
    }

    letters = malloc((strlen(str) * 2 * sizeof(Node))-1); // dans le pire des cas, on a qu'une occurance par lettre
    if (letters == NULL) {
        exit(0);
    }

    for (int i = 0; i < strlen(str); i++) {
        Node *letter = &letters[i];
        if (is_char_in_tree(str[i], letters, *len_tree) == 0) {
            letter->freq = count_chr(str[i], str);
            letter->chr = str[i];
            letter->is_leaf = 1;
            letter->code = "";
            letter->left = NULL;
            letter->right = NULL;
            (*len_tree)++;
        }
    }

    return letters;
}

int count_chr(const char chr, const char str[]) {
    int result = 0;

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == chr) {
            result ++;
        }
    }

    return result;
}

char is_char_in_tree(const char chr, const Node *tree, const int len_tree) {
    for (int i = 0; i < len_tree; i++) {
        if (tree[i].chr == chr) {
            return 1;
        }
    }
    return 0;
}

void print_tree(const Node *tree, const int len_tree) {
    printf("Nodes contents:\n");
    for (int i = 0; i < len_tree; i++) {
        if (tree[i].is_leaf) {
            printf("  [%d] Letter -> freq: %d, chr: '%c', is_leaf: %d, code: '%s'\n", i, tree[i].freq, tree[i].chr, tree[i].is_leaf, tree[i].code);
        } else {
            printf("  [%d] Node -> freq: %d, is_leaf: %d, left_letter: '%c', right_letter: '%c'\n", i, tree[i].freq, tree[i].is_leaf, tree[i].left->chr, tree[i].right->chr);
        }
    }
}

void sort_queue(Node *queue[], int len_queue) {
    Node *temp;

    for (int i = 0; i < len_queue - 1; i++) {
        for (int j = 0; j < len_queue - i - 1; j++) {
            if (queue[j]->freq > queue[j+1]->freq) {
                temp = queue[j];
                queue[j] = queue[j+1];
                queue[j+1] = temp;
            }
        }
    }
}

Node** copy_tree(Node tree[], int *len_tree, int *len_queue) {
    Node **queue = malloc(*len_tree * sizeof(Node *));
    if (queue == NULL) {
        exit(1);
    }

    for (int i = 0; i < *len_tree; i++) {
        queue[i] = &tree[i];
    }

    *len_queue = *len_tree;
    return queue;
}

void create_new_node(Node *tree[], Node **queue[], int *len_tree, int *len_queue) {
    Node *new_node = &(*tree)[*len_tree];
    new_node->freq = (*queue)[0]->freq + (*queue)[1]->freq;
    new_node->chr = '\0';
    new_node->is_leaf = 0;
    new_node->left = (*queue)[0];
    new_node->right = (*queue)[1];

    (*len_tree)++;

    for (int i = 2; i < *len_queue; i++) {
        (*queue)[i - 2] = (*queue)[i];
    }
    *len_queue -= 2;

    (*queue)[*len_queue] = new_node;
    (*len_queue)++;

    sort_queue(*queue, *len_queue);
}

void set_code(Node *node, char acc[], int len) {
    if (node->is_leaf) {
        acc[len] = '\0';
        node->code = strdup(acc); // alloue une copie propre
        return;
    }
    if (node->left != NULL) {
        acc[len] = '0';
        set_code(node->left, acc, len+1);
    }
    if (node->right != NULL) {
        acc[len] = '1';
        set_code(node->right, acc, len+1);
    }
}

void print_compress(Node tree[], int len_tree, int unique_letter, char str[]) {
    char acc[unique_letter*strlen(str)];
    int len = 0;

    for (int i = 0; i < strlen(str); i++) {
        for (int j = 0; j < len_tree; j++) {
            if (tree[j].is_leaf && tree[j].chr == str[i]) {
                for (int k = 0; tree[j].code[k] != '\0'; k++) {
                    acc[len++] = tree[j].code[k];
                }
            }
        }
    }
    acc[len] = '\0';
    printf("La chaine '%s' compressee est: %s", str, acc);
}