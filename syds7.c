//implement a dictonaty using bst where the dicitionary stores the key words and its meaning 
//(1) insert a key word 
//(2) delete a keyword 
//(3) create mirror and display level wise
//(4) copy


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct node {
    char word[MAX];
    char meaning[MAX];
    struct node *left, *right;
} NODE;

NODE *root = NULL;

NODE *createNode(const char *w, const char *m) {
    NODE *t = (NODE *)malloc(sizeof(NODE));
    strcpy(t->word, w);
    strcpy(t->meaning, m);
    t->left = t->right = NULL;
    return t;
}


NODE *insert(NODE *r, const char *w, const char *m) {
    if (r == NULL) return createNode(w, m);
    int cmp = strcmp(w, r->word);
    if (cmp == 0) { strcpy(r->meaning, m); return r; }
    if (cmp < 0) r->left  = insert(r->left,  w, m);
    else         r->right = insert(r->right, w, m);
    return r;
}



NODE *findMin(NODE *r) { while (r->left) r = r->left; return r; }

NODE *delete(NODE *r, const char *w) {
    if (r == NULL) return NULL;
    int cmp = strcmp(w, r->word);
    if (cmp < 0)      r->left  = delete(r->left, w);
    else if (cmp > 0) r->right = delete(r->right, w);
    else {
        if (!r->left)  { NODE *t = r->right; free(r); return t; }
        if (!r->right) { NODE *t = r->left;  free(r); return t; }
        NODE *succ = findMin(r->right);
        strcpy(r->word, succ->word); strcpy(r->meaning, succ->meaning);
        r->right = delete(r->right, succ->word);
    }
    return r;
}


NODE *mirror(NODE *r) {
    if (!r) return NULL;
    NODE *t = createNode(r->word, r->meaning);
    t->left  = mirror(r->right);
    t->right = mirror(r->left);
    return t;
}

void display(NODE *r)
{
    if (r) {
        display(r->left);
        printf("%-15s : %s\n", r->word, r->meaning);
        display(r->right);
    }
}

void displayLevel(NODE *root) {
    if (!root) return;
    NODE *queue[MAX];
    int i, n = 0;
    queue[n++] = root;
    for (i = 0; i < n; ++i) {
        NODE *cur = queue[i];
        printf("%-15s: %s\n", cur->word, cur->meaning);
        if (cur->left)  queue[n++] = cur->left;
        if (cur->right) queue[n++] = cur->right;
    }
}

NODE *copy(NODE *r) {
    if (!r) return NULL;
    NODE *t = createNode(r->word, r->meaning);
    t->left  = copy(r->left);
    t->right = copy(r->right);
    return t;
}


int main(void) {
    int ch;
    char w[MAX], m[MAX];
    NODE *mir = NULL, *cpy = NULL;

    printf("How many words are there?\n");
    int n; scanf("%d", &n); getchar();
    for (int i = 0; i < n; ++i) {
        printf("Word    : "); fgets(w, MAX, stdin); w[strcspn(w, "\n")] = 0;
        printf("Meaning : "); fgets(m, MAX, stdin); m[strcspn(m, "\n")] = 0;
        root = insert(root, w, m);
    }
    
    printf("\nCurrent Dictionary:\n");
    display(root);

    do  {
        printf("\n1.Insert  \n2.Delete  \n3.Mirror  \n4.Copy  \n5.Display in order \n6.Display level wise \n0.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) break; getchar();
        switch (ch) {
        case 1:
            printf("Word    : "); fgets(w, MAX, stdin); w[strcspn(w, "\n")] = 0;
            printf("Meaning : "); fgets(m, MAX, stdin); m[strcspn(m, "\n")] = 0;
            root = insert(root, w, m);
            display(root);
            break;
        case 2:
            printf("Delete  : "); fgets(w, MAX, stdin); w[strcspn(w, "\n")] = 0;
            root = delete(root, w);
            display(root);
            break;
        case 3:
            mir = mirror(root);
            printf("\nMirror level wise:\n"); displayLevel(mir);
            break;
        case 4:
            cpy = copy(root);
            printf("\nCopy in order:\n"); display(cpy);
            break;
        case 5:
            printf("\nDictionary Inorder:\n");
             display(root);
             break;
        case 6:
            printf("\nDictionary Level wise:\n");
             displayLevel(root);
             break;
        case 0:
                printf("Exiting program. Goodbye!o(*￣▽￣*)ブ\n");
                ch = 0;
                break;
            default:
                printf("Invalid choice(* ￣︿￣). Please try again.\n");
        }
    } while (ch != 0);

    return 0;
}
 