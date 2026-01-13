/*******************************************************************************
 * Name        : bstree.c
 * Author      : Justin Synnott
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System
 ******************************************************************************/
#include "bstree.h"

void add_node(void* data, size_t bytes, tree_t* tree, int (*cmpr)(void*,void*)){
    node_t* new_Node = (node_t*) malloc(sizeof(node_t));
    new_Node->left = NULL;
    new_Node->right = NULL;
    new_Node->data = malloc(bytes);

    if(tree->root == NULL){
        tree->root = new_Node;
    }
    else{
        node_t* parent = tree->root;
        node_t* current = tree->root;
        while(current != NULL){
            parent = current;
            if((*cmpr)(data,current->data) == -1)
                current = current->left;
            else current = current->right;
        }

        if((*cmpr)(data,parent->data) == -1){
            parent->left = new_Node;
        }
        else{
            parent->right = new_Node;
        }
    }
    
    char* node_data = (char*)new_Node->data;
    char* input_data = (char*)data;
    for(int i = 0; i < bytes; i++){
        node_data[i] = input_data[i];
    }

}

void print_tree(node_t* node, void (*print)(void*)){
    if(node->left == NULL && node->right == NULL){
        (*print)(node->data);
    }
    else if(node->left != NULL && node->right != NULL){
        print_tree(node->left, (*print));
        (*print)(node->data);
         print_tree(node->right, (*print));
    }
    else if(node->left != NULL){
        print_tree(node->left, (*print));
        (*print)(node->data);
    }
    else if(node->right != NULL){
        (*print)(node->data);
        print_tree(node->right, (*print));
    }
}

void destroy_helper(node_t* node){
    if(node == NULL){
        return;
    }

    destroy_helper(node->left);
    destroy_helper(node->right);

    free(node->data);
    free(node);

}

void destroy(tree_t* tree){
    destroy_helper(tree->root);
    tree->root = NULL;
}