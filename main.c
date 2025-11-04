#include <stdio.h>
#include "main.h"

#include <stdlib.h>
#include <string.h>

int main(void) {
    char str[] = "hello";
    int result = huffman_compress(str);
    if (result != 0) {
        fprintf(stderr, "Erreur lors de la compression\n");
        return 1;
    }
    return 0;
}

int huffman_compress(const char str[]) {
    // Vérification des paramètres
    if (str == NULL) {
        fprintf(stderr, "Erreur: chaîne NULL\n");
        return -1;
    }

    size_t str_len = strlen(str);
    if (str_len == 0) {
        fprintf(stderr, "Erreur: chaîne vide\n");
        return -1;
    }

    Node *tree = NULL;
    Node **queue = NULL;
    int len_tree = 0;
    int len_queue = 0;

    tree = get_letters_frequency(str, &len_tree);
    if (tree == NULL) {
        return -1;
    }

    const int unique_letter = len_tree;
    queue = copy_tree(tree, &len_tree, &len_queue);
    if (queue == NULL) {
        free(tree);
        return -1;
    }

    sort_queue(queue, len_queue);

    while (len_queue > 1) {
        create_new_node(&tree, &queue, &len_tree, &len_queue);
    }

    Node *root = &tree[len_tree - 1];
    
    // Allocation dynamique au lieu de VLA
    char *acc = malloc((unique_letter + 1) * sizeof(char));
    if (acc == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour acc\n");
        free(tree);
        free(queue);
        return -1;
    }

    set_code(root, acc, 0);
    print_tree(tree, len_tree);

    // Allocation dynamique pour la chaîne compressée
    // Taille max : nombre de bits = longueur chaîne * profondeur max arbre
    char *compressed_str = malloc((unique_letter * str_len + 1) * sizeof(char));
    if (compressed_str == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour compressed_str\n");
        free(acc);
        free_tree_codes(tree, len_tree);
        free(tree);
        free(queue);
        return -1;
    }

    get_compress(tree, len_tree, str, compressed_str, str_len);
    printf("La chaine '%s' compressee est: %s\n", str, compressed_str);

    // Allocation pour la chaîne décompressée
    char *decompressed_str = malloc((str_len + 1) * sizeof(char));
    if (decompressed_str == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour decompressed_str\n");
        free(compressed_str);
        free(acc);
        free_tree_codes(tree, len_tree);
        free(tree);
        free(queue);
        return -1;
    }

    decode(tree, len_tree, compressed_str, decompressed_str);
    printf("La chaine '%s' decompressee est: %s\n", compressed_str, decompressed_str);

    // Libération de toute la mémoire
    free(decompressed_str);
    free(compressed_str);
    free(acc);
    free_tree_codes(tree, len_tree);
    free(tree);
    free(queue);

    return 0;
}

Node* get_letters_frequency(const char str[], int *len_tree) {
    Node *letters = NULL;
    size_t str_len = strlen(str);

    if (str_len == 0) {
        *len_tree = 0;
        return NULL;
    }

    // Correction: allocation correcte (sans -1)
    // Maximum possible: chaque caractère est unique
    letters = malloc(str_len * 2 * sizeof(Node));
    if (letters == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour letters\n");
        return NULL;
    }

    // Initialisation
    *len_tree = 0;

    // Optimisation: stocker strlen dans une variable
    for (size_t i = 0; i < str_len; i++) {
        Node *letter = &letters[*len_tree];
        if (is_char_in_tree(str[i], letters, *len_tree) == 0) {
            letter->freq = count_chr(str[i], str, str_len);
            letter->chr = str[i];
            letter->is_leaf = 1;
            letter->code = NULL;  // NULL au lieu de ""
            letter->left = NULL;
            letter->right = NULL;
            (*len_tree)++;
        }
    }

    return letters;
}

int count_chr(const char chr, const char str[], size_t str_len) {
    int result = 0;

    // Optimisation: str_len passé en paramètre
    for (size_t i = 0; i < str_len; i++) {
        if (str[i] == chr) {
            result++;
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
            const char *code = tree[i].code ? tree[i].code : "(none)";
            printf("  [%d] Letter -> freq: %d, chr: '%c', is_leaf: %d, code: '%s'\n", 
                   i, tree[i].freq, tree[i].chr, tree[i].is_leaf, code);
        } else {
            // Vérification de NULL avant d'accéder
            char left_chr = (tree[i].left && tree[i].left->is_leaf) ? tree[i].left->chr : '?';
            char right_chr = (tree[i].right && tree[i].right->is_leaf) ? tree[i].right->chr : '?';
            printf("  [%d] Node -> freq: %d, is_leaf: %d, left_letter: '%c', right_letter: '%c'\n", 
                   i, tree[i].freq, tree[i].is_leaf, left_chr, right_chr);
        }
    }
}

void sort_queue(Node *queue[], int len_queue) {
    for (int i = 0; i < len_queue - 1; i++) {
        for (int j = 0; j < len_queue - i - 1; j++) {
            if (queue[j]->freq > queue[j+1]->freq) {
                Node *temp = queue[j];
                queue[j] = queue[j+1];
                queue[j+1] = temp;
            }
        }
    }
}

Node** copy_tree(Node tree[], const int *len_tree, int *len_queue) {
    if (tree == NULL || len_tree == NULL || *len_tree <= 0) {
        return NULL;
    }

    Node **queue = malloc(*len_tree * sizeof(Node *));
    if (queue == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour queue\n");
        return NULL;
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
    new_node->code = NULL;
    new_node->left = (*queue)[0];
    new_node->right = (*queue)[1];

    (*len_tree)++;

    // Décalage de la queue
    for (int i = 2; i < *len_queue; i++) {
        (*queue)[i - 2] = (*queue)[i];
    }
    *len_queue -= 2;

    (*queue)[*len_queue] = new_node;
    (*len_queue)++;

    sort_queue(*queue, *len_queue);
}

void set_code(Node *root, char acc[], int len) {
    if (root == NULL) {
        return;
    }

    if (root->is_leaf) {
        acc[len] = '\0';
        // Cas spécial: arbre avec un seul noeud
        if (len == 0) {
            root->code = strdup("0");
        } else {
            root->code = strdup(acc);
        }
        
        if (root->code == NULL) {
            fprintf(stderr, "Erreur d'allocation pour code\n");
        }
        return;
    }

    if (root->left != NULL) {
        acc[len] = '0';
        set_code(root->left, acc, len + 1);
    }

    if (root->right != NULL) {
        acc[len] = '1';
        set_code(root->right, acc, len + 1);
    }
}

void get_compress(const Node tree[], int len_tree, const char str[], char compressed_str[], size_t str_len) {
    int len = 0;

    // Optimisation: str_len passé en paramètre
    for (size_t i = 0; i < str_len; i++) {
        for (int j = 0; j < len_tree; j++) {
            if (tree[j].is_leaf && tree[j].chr == str[i]) {
                if (tree[j].code != NULL) {
                    // Optimisation: calculer la longueur du code une seule fois
                    size_t code_len = strlen(tree[j].code);
                    for (size_t k = 0; k < code_len; k++) {
                        compressed_str[len++] = tree[j].code[k];
                    }
                }
                break;  // Sortir de la boucle interne une fois trouvé
            }
        }
    }
    compressed_str[len] = '\0';
}

void decode(const Node tree[], int len_tree, const char compressed_str[], char decompressed_str[]) {
    if (compressed_str == NULL || decompressed_str == NULL) {
        return;
    }

    int len = 0;
    int offset = 0;
    size_t compressed_len = strlen(compressed_str);

    // Optimisation: éviter strlen dans la boucle
    for (size_t i = 0; i < compressed_len + 1; i++) {
        // Allocation sur la pile au lieu de VLA répété
        char temp[256];  // Taille max raisonnable pour un code Huffman
        int temp_len = i - offset;
        
        if (temp_len >= 256) {
            fprintf(stderr, "Code trop long\n");
            break;
        }

        strncpy(temp, compressed_str + offset, temp_len);
        temp[temp_len] = '\0';

        for (int j = 0; j < len_tree; j++) {
            if (tree[j].is_leaf && tree[j].code != NULL && strcmp(tree[j].code, temp) == 0) {
                decompressed_str[len++] = tree[j].chr;
                offset = i;
                break;
            }
        }
    }
    decompressed_str[len] = '\0';
}

void free_tree_codes(Node *tree, int len_tree) {
    if (tree == NULL) {
        return;
    }

    for (int i = 0; i < len_tree; i++) {
        if (tree[i].code != NULL) {
            free(tree[i].code);
            tree[i].code = NULL;
        }
    }
}