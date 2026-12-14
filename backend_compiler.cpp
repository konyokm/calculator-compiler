#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

// #define ONDEBUG
#define HTML

#include "compiler.h"

struct Variable_ass {
    int         mem_pointer;
    const char  *name;  
    bool        inited;
};

struct Assembly {
    Variable_ass **vars;
    int          amount;
    int          i;
    int          jmp_amount;
};



const char *input_file =    "backend_output.txt";
const char *output_file =   "compiled.txt";

Node            *Get_word               (FileInput *file, Assembly *ass);
Node            *Get_node               (FileInput *file, Assembly *ass);
Node            *Get_Tree               (FileInput *file, Assembly *ass);
bool            comp                    (FileInput *file, const char *ref);
void            SyntaxError             (FileInput *file, const char *expected);
char            *read_file              (const char *filename);
FileInput       *FileInput_Init         (const char *str);
Assembly        *Assembly_Init          ();
Variable_ass    *Variable_Init          (const char *name, int pointer);
void            transfer_to_assembler   (FILE *fp, Node *node, Assembly *ass);
void            Add_Var                 (Assembly *ass, Variable_ass *var);

int in_Ass(Assembly *ass, const char *name) {

    for (int i = 0; i < ass->i; i++) {
        if (strcmp(ass->vars[i]->name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void Ass_Dump(Assembly *ass) {
    printf("\n\nAssembly Dump\n\n");
    printf("i:      %d\n"
           "amount: %d\n\n", ass->i, ass->amount);

    for (int i = 0; i < ass->i; i++) {
        printf("name: <%s>\n"
               "mem_pointer: %d\n\n", ass->vars[i]->name, ass->vars[i]->mem_pointer);
    }
}

void SyntaxError(FileInput *file, const char *expected = "\0") {

    printf(UNDERLINED_RED "\n\nWe gonna have a problem here:\n" WHITE);

    for (int i = 0; i < file->p; i++) {
        printf("%c", file->str[i]);
    }


    printf(YELLOW "\nNote: expected - <%s>\n" WHITE, expected);
    printf(YELLOW "\nfile->p = %d\n\n" WHITE, file->p);


    abort();
}

bool comp(FileInput *file, const char *ref) {

    int size = strlen(ref);

    for(int i = 0; i < size; i++) {
        if (file->str[i + file->p] != ref[i]) {
            return false;
        }
    }

    return true;
}

Node *Get_word(FileInput *file, Assembly *ass) {

    

    Equation *eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *ans = node_Init("0", eq, 0);

    char *name = (char *) calloc(max_com_size, sizeof(char));
    int i = 0;    

    bool was_var = false;

    if ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || comp(file, plus_sign_reverse) ||
        comp(file, minus_sign_reverse) || comp(file, equal_sign_reverse) ||comp(file, mul_sign_reverse) ||
        comp(file, mul_sign_reverse) ||comp(file, div_sign_reverse) ||comp(file, pow_sign_reverse) ||
        '0' <= sym && sym <= '9') {
        was_var = true;
        name[i] = sym;
        i++;
        file->p++;

        while ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || '0' <= sym && sym <= '9' || sym == '_') {

            name[i] = sym;
            file->p++;
            i++;
        }

    }

    if ('0' <= name[0] && name[0] <= '9') {
        ans->eq->type = VALUE;
        ans->eq->value = atof(name);

    } else if (!(strcmp(name, in_func_reverse) == 0)    && !(strcmp(name, out_func_reverse) == 0)  && !(strcmp(name, if_func_reverse) == 0) && 
               !(strcmp(name, while_func_reverse) == 0) && !(strcmp(name, plus_sign_reverse) == 0) && !(strcmp(name, minus_sign_reverse) == 0) && 
               !(strcmp(name, equal_sign_reverse) == 0) && !(strcmp(name, mul_sign_reverse) == 0)  && !(strcmp(name, div_sign_reverse) == 0) && 
               !(strcmp(name, pow_sign_reverse) == 0)   && !(strcmp(name, conductor) == 0)         && !(strcmp(name, main_conductor) == 0) && 
               !(strcmp(name, variables) == 0)          && !(strcmp(name, body) == 0)) {
        
        ans->eq->type = VARIABLE;
        ans->eq->variable = OTHER;
        
        if (in_Ass(ass, name) == -1) {
            Variable_ass *var = Variable_Init(name, ass->i);
            Add_Var(ass, var);
        }
    }

    

    ans->val = name;

    if (was_var == false) return NULL;

    return ans;

}

Node *Get_node(FileInput *file, Assembly *ass) {

    Skip_Spaces
    printf("<%c>", sym);


    if (comp(file, "nill")) {
        file->p += 4;
        return NULL;
    }
    printf("<%c>", sym);

    Skip_Spaces

    Node *ans = Get_word(file, ass);

    Skip_Spaces
    printf("<%c>\n", sym);

if (ans != NULL) {

    Skip_Spaces

    file->p++;

    Skip_Spaces

    Node *node1 = Get_node(file, ass);

    file->p++;

    Skip_Spaces

    file->p++;

    Skip_Spaces


    Node *node2 = Get_node(file, ass);

    Skip_Spaces

    file->p++;

    Skip_Spaces

    if (node1 != NULL) Add_Branch(ans, node1, LEFT);
    if (node2 != NULL) Add_Branch(ans, node2, RIGHT);

    return ans;
}
}

Node *Get_Tree(FileInput *file, Assembly *ass) {

    Skip_Spaces

    file->p++;

    Skip_Spaces

    Node *ans = Get_node(file, ass);

    Skip_Spaces


    return ans;
}

FileInput *FileInput_Init(const char *str) {
    FileInput *ans = (FileInput *) calloc(1, sizeof(FileInput));

    ans->p = 0;
    ans->str = str;

    return ans;
}

Assembly *Assembly_Init() {
    Assembly *ans = (Assembly *) calloc(1, sizeof(Assembly));

    ans->amount =       2;
    ans->i =            0;
    ans->jmp_amount =    0;
    ans->vars   =       (Variable_ass **) calloc(ans->amount, sizeof(Variable_ass *));

    return ans;
}

Variable_ass *Variable_Init(const char *name, int pointer) {
    Variable_ass *ans = (Variable_ass *) calloc(1, sizeof(Variable_ass));

    ans->name = name;
    ans->mem_pointer = pointer;
    ans->inited = false;

    return ans;
}

void Add_Var(Assembly *ass, Variable_ass *var) {
    if (ass->i <= ass->amount) {
        ass->vars = (Variable_ass **) realloc(ass->vars, 2 * ass->amount * sizeof(Variable_ass *));
        if (ass->vars == NULL) perror("\n\nUNABLE TO REALLOC\n\n");
        ass->amount *= 2;
    }

    ass->vars[ass->i] = var;
    ass->i++;
}

char *read_file(const char *filename) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
        return NULL;
    }

    char *ans = (char *) calloc(min_size, sizeof(char));
    int size = min_size;
    int i = 0;

    while (true) {
        char c = getc(fp);
        if (c == EOF) break;

        if (size == i) {
            size *= 2;
            ans = (char *) realloc(ans, sizeof(char) * size);
        }

        ans[i] = c;
        i++;
    }

    return ans;

}

//--------------------------------------------------------------------------------------

void transfer_to_assembler(FILE *fp, Node *node, Assembly *ass) {
    
    if (strcmp(node->val, out_func_reverse) == 0) {
        fprintf(fp, "PUSH %d\n", in_Ass(ass, node->left->val));
        fprintf(fp, "POP c\n");
        fprintf(fp, "PUSHm [c]\n");
        fprintf(fp, "OUT\n\n");

    } else if (strcmp(node->val, in_func_reverse) == 0) {
        fprintf(fp, "IN\n\n");

    } else if (strcmp(node->val, if_func_reverse) == 0) {
        fprintf(fp, "PUSH 0\n");
        transfer_to_assembler(fp, node->left,  ass);
        fprintf(fp, "JMPAE %d\n", 2 * ass->jmp_amount);
        fprintf(fp, "JMP %d\n", 2 * ass->jmp_amount + 1);
        fprintf(fp, ":%d\n", 2 * ass->jmp_amount);
        transfer_to_assembler(fp, node->right, ass);
        fprintf(fp, ":%d\n\n", 2 * ass->jmp_amount + 1);
        ass->jmp_amount += 1;

    } else if (strcmp(node->val, while_func_reverse) == 0) {
        printf("!");
        fprintf(fp, ":%d\n", 2 * ass->jmp_amount);
        fprintf(fp, "PUSH 0\n");
        transfer_to_assembler(fp, node->left,  ass);
        fprintf(fp, "JMPB %d\n", 2 * ass->jmp_amount + 1);
        transfer_to_assembler(fp, node->right, ass);
        fprintf(fp, "JMP %d\n", 2 * ass->jmp_amount);
        fprintf(fp, ":%d\n", 2 * ass->jmp_amount + 1);
        printf("!");
        ass->jmp_amount += 1;

    } else if (strcmp(node->val, plus_sign_reverse) == 0) {
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass);
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass);
        fprintf(fp, "ADD\n\n");

    } else if (strcmp(node->val, minus_sign_reverse) == 0) {
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass);
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass);
        fprintf(fp, "SUB\n\n");

    } else if (strcmp(node->val, mul_sign_reverse) == 0) {
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass);
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass);
        fprintf(fp, "MULT\n\n");

    } else if (strcmp(node->val, div_sign_reverse) == 0) {
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass);
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass);
        fprintf(fp, "DIV\n\n");

    } else if (strcmp(node->val, equal_sign_reverse) == 0) {
        if (node->right != NULL) transfer_to_assembler(fp, node->right, ass);
        printf("\n\n\n<%s>\n\n\n", node->left->val);
        fprintf(fp, "PUSH %d\n", in_Ass(ass, node->left->val));
        fprintf(fp, "POP a\n");
        fprintf(fp, "POPm [a]\n\n");

    } else if (node->eq->type == VARIABLE) {
        fprintf(fp, "PUSH %d\n", in_Ass(ass, node->val));
        fprintf(fp, "POP b\n");
        fprintf(fp, "PUSHm [b]\n\n");

    } else if (node->eq->type == VALUE) {
        fprintf(fp, "PUSH %lg\n", node->eq->value);

    } else {
        if (node->left != NULL)  transfer_to_assembler(fp, node->left, ass);
        if (node->right != NULL) transfer_to_assembler(fp, node->right, ass);
    }

    

}

//-------------------------------------------------------------------------------------

int main() {

    HTML_Dump *dmp = dmp_Init();
    Assembly *ass = Assembly_Init();

    char *data = read_file(input_file);

    printf("<%s>", data);

    FileInput *file = FileInput_Init(data);
    printf(GREEN "\n\nDONE\n\n" WHITE);

    Node *ans = Get_Tree(file, ass);
    printf(GREEN "\n\nDONE\n\n" WHITE);
    assert(ans != NULL);
    Ass_Dump(ass);

    update_html(dmp, ans);

    FILE *fp = fopen(output_file, "w");
    if (fp == NULL) perror(RED "\n\nUNABLE TO OPEN FILE\n\n" WHITE);

    transfer_to_assembler(fp, ans, ass);
    fprintf(fp, "HLT");

    printf(GREEN "\n\nTRANSFERED\n\n" WHITE);

}


