#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>

// #define ONDEBUG
#define HTML

#include "tree.h"

#define sym file->str[file->p] 

#define Skip_Spaces while (isspace(sym)) {\
                        file->p++;\
                    }



const int min_size   =      256;
const int max_var_size =    32;
const char stop_sign =      '$';
const int max_var_num =     10;
const char EOL =            ';';

struct Variable {
    Node *name_node;
    Node *value_node;

    char    *name;
    double  value;
};

struct Program {
    Node    **variables;
    int     var_num;
    int     free;
};

struct FileInput {
    const char  *str;
    int         p;
};

Node *Get_Grammar   (FileInput *file);
Node *Get_Number    (FileInput *file);
Node *Get_Sum       (FileInput *file, Program *program);
Node *Get_Mul       (FileInput *file, Program *program);
Node *Get_Brackets  (FileInput *file, Program *program);
Node *Get_Var       (FileInput *file, Program *program, bool init);
void *Get_Var_Init  (FileInput *file, Program* program);

void SyntaxError    (FileInput *file, char expected);
void Simplifier     (Node *root, Node *node, HTML_Dump *dmp, LATEX_Dump *tex_dmp);
Node *solve         (Node *root, HTML_Dump *dmp, LATEX_Dump *tex_dmp);

Program     *Program_init   ();
// Variable    *Variable_init  (Node *var_name, Node *value);

//---------------------------------------------------------------------------------------------------------------

Program *Program_init() {
    Program *ans = (Program *) calloc(1, sizeof(Program));

    // Variable *arr = (Variable *) calloc(max_var_num, sizeof(Variable));
    Node **arr = (Node **) calloc(max_var_num, sizeof(Node *));

    ans->var_num =   max_var_num;
    ans->variables = arr;
    ans->free =      0;

    return ans;
}

void Program_Dump(Program *program) {
    printf(BOLD_GREEN "\n==========================================================================\n\n" WHITE);

    printf(BLUE "var_num:\t%d\n"
                "free:   \t%d\n" WHITE, program->var_num, program->free);

    for (int i = 0; i < program->free; i++) {
        Node_dump(program->variables[i], 0, i);
    }
    printf(BOLD_GREEN "\n\n==========================================================================\n\n\n" WHITE);

}

Node *Find_var(Program *program, char *name) {

    printf("\n\n<%s>\n\n", name);

    for (int i = 0; i < program->free; i++) {
        if (strcmp(program->variables[i]->val, name) == 0) {
            return program->variables[i];
        }
    }

    return NULL;
}

void SyntaxError(FileInput *file, char expected = '\0') {

    printf(UNDERLINED_RED "\n\nSYNTAX ERROR\n" WHITE);
    printf("%s\n", file->str);
    
    for (int i = 0; i < file->p; i++) {
        printf(" ");
    }
    printf(BLUE "^" WHITE);

    printf(YELLOW "\nNote: expected - <%c>\n\n" WHITE, expected);

    abort();
}

void *Get_Var_Init(FileInput *file, Program* program) {
    if (sym == 'v' && file->str[file->p + 1] == 'a' && file->str[file->p + 2] == 'r') {
        file->p += 3;

        Skip_Spaces

        Node *var = Get_Var(file, program, true);

        Skip_Spaces

        if (sym != '=') SyntaxError(file, '=');
        file->p++;

        Skip_Spaces

        Node *val = Get_Sum(file, program);

        solve(val, NULL, NULL);
        
        Skip_Spaces

        if (sym != EOL) SyntaxError(file, EOL);
        file->p++;

        Skip_Spaces    

        var->eq->value = val->eq->value;
        
        if (program->free == program->var_num) {
            program->variables = (Node **) realloc(program->variables, program->var_num * 2 * sizeof(Node *));
            program->var_num *= 2;
        }
        
        program->variables[program->free] = var;
        program->free++;

    }
}

Node *Get_Var(FileInput *file, Program *program, bool init = false) {

    

    Equation *eq = Eq_Init(VARIABLE, NONE_OP, 0, OTHER);
    Node *ans = node_Init("0", eq, 0);

    char *name = (char *) calloc(max_var_size, sizeof(char));
    int i = 0;    

    bool was_var = false;

    if ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z') {
        was_var = true;
        name[i] = sym;
        i++;
        file->p++;

        while ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || '0' <= sym && sym <= '9') {

            name[i] = sym;
            file->p++;
            i++;
        }

    }

    ans->val = name;

    if (was_var == false) return NULL;
    if (Find_var(program, ans->val) == NULL && init == false) {
        printf(RED "UNKWNOWN VARIABLE: <%s>" WHITE, ans->val);
        abort();
    }

    return ans;

}

Node *Get_Pow(FileInput *file, Program *program) {

    Skip_Spaces

    Node *val1 = Get_Brackets(file, program);
    
    Skip_Spaces

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, POW, 0, NONE_VAR);
    Node *val = node_Init("^", eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (sym == '^') {

        was_sum = true;

        int op = sym;
        file->p++;
        
        Skip_Spaces

        Node *val2 = Get_Brackets(file, program);
        
        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, 'n');

        char *buff = (char *) calloc(1, sizeof(char));
        sprintf(buff, "^");

        
        
        val->val = buff;

        if (i == 0) {
            Add_Branch(val, val2, RIGHT, NULL);

        } else {
            Add_Branch(val, prev->right, LEFT, NULL);
            Add_Branch(val, val2, RIGHT, NULL);
            Add_Branch(prev, val, RIGHT, NULL);
            
        }


        prev = val;
        eq = Eq_Init(OPERATOR, POW, 0, NONE_VAR);
        val = node_Init("^", eq, 0);
        i++;

    }

    if (was_sum) {
        Add_Branch(ans, val1, LEFT,  NULL);
        return ans;
    }

    return val1;
}

Node *Get_Brackets(FileInput *file, Program *program) {

    printf("<%c> - %d\n", sym, file->p);

    if (sym == '(') {
        
        file->p++;
    
        Skip_Spaces

        Node *val = Get_Sum(file, program);
        
        Skip_Spaces
        
        if (sym != ')') SyntaxError(file, ')');
        file->p++;

        return val;

    } else if ('0' <= sym && sym <= '9') {

        Skip_Spaces

        Node *val = Get_Number(file);
        
        Skip_Spaces
        return val;

    } else {
        
        Skip_Spaces

        Node *val = Get_Var(file, program);
        
        Skip_Spaces
        return val;


    }
    
}

Node *Get_Mul(FileInput *file, Program *program) {
    
    Skip_Spaces

    Node *val1 = Get_Pow(file, program);
    
    Skip_Spaces

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, MUL, 0, NONE_VAR);
    Node *val = node_Init("0", eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (sym == '*' || sym == '/') {

        was_sum = true;

        int op = sym;
        file->p++;
        
        Skip_Spaces

        Node *val2 = Get_Pow(file, program);
        
        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, 'n');

        char *buff = (char *) calloc(1, sizeof(char));

        if (op == '*') {
            sprintf(buff, "*");

        } else {
            sprintf(buff, "/");
            val->eq->op_type = DIV;
        }
        
        val->val = buff;

        if (i == 0) {
            Add_Branch(val, val2, RIGHT, NULL);

        } else {
            Add_Branch(val, prev->right, LEFT, NULL);
            Add_Branch(val, val2, RIGHT, NULL);
            Add_Branch(prev, val, RIGHT, NULL);
            
        }


        prev = val;
        eq = Eq_Init(OPERATOR, MUL, 0, NONE_VAR);
        val = node_Init("0", eq, 0);
        i++;

    }

    if (was_sum) {
        Add_Branch(ans, val1, LEFT,  NULL);
        return ans;
    }

    return val1;

}

Node *Get_Sum(FileInput *file, Program *program) {

    Skip_Spaces

    Node *val1 = Get_Mul(file, program);

    Skip_Spaces

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, ADD, 0, NONE_VAR);
    Node *val = node_Init("0", eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (sym == '+' || sym == '-') {

        was_sum = true;

        int op = sym;
        file->p++;

        Skip_Spaces

        Node *val2 = Get_Mul(file, program);

        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, 'n');

        char *buff = (char *) calloc(1, sizeof(char));

        if (op == '+') {
            sprintf(buff, "+");

        } else {
            sprintf(buff, "-");
            val->eq->op_type = SUB;
        }
        
        val->val = buff;

        if (i == 0) {
            Add_Branch(val, val2, RIGHT, NULL);

        } else {
            Add_Branch(val, prev->right, LEFT, NULL);
            Add_Branch(val, val2, RIGHT, NULL);
            Add_Branch(prev, val, RIGHT, NULL);
            
        }


        prev = val;
        eq = Eq_Init(OPERATOR, ADD, 0, NONE_VAR);
        val = node_Init("0", eq, 0);
        i++;

    }

    if (was_sum) {
        Add_Branch(ans, val1, LEFT,  NULL);
        return ans;
    }

    return val1;

}

Node *Get_Grammar(FileInput *file) {

    Program *program = Program_init();

    Skip_Spaces

    if (sym == 'v' && file->str[file->p + 1] == 'a' && file->str[file->p + 2] == 'r') {
        Get_Var_Init(file, program);

    }

    Skip_Spaces

    Node *val = Get_Sum(file, program);

    Skip_Spaces

    if (sym != stop_sign) {
        SyntaxError(file, stop_sign);
    }
    

    file->p++;

    Program_Dump(program);

    return val;

}

Node *Get_Number(FileInput *file) {

    int val = 0;

    Equation *eq = Eq_Init(VALUE, NONE_OP, 0, NONE_VAR);
    Node *ans = node_Init("0", eq, 0);
    
    bool was_num = false;

    while ('0' <= sym && sym <= '9') {
        was_num = true;

        val = val * 10 + sym - '0';
        file->p++;
    }


    ans->eq->value = val;

    char *buff = (char *) calloc(file->p, sizeof(char));
    sprintf(buff, "%d", val);
    ans->val = buff;

    if (was_num == false) return NULL;

    return ans;

}

FileInput *FileInput_Init(const char *str) {
    FileInput *ans = (FileInput *) calloc(1, sizeof(FileInput));

    ans->p = 0;
    ans->str = str;

    return ans;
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

void Simplifier(Node *root, Node *node, HTML_Dump *dmp, LATEX_Dump *tex_dmp) {

    if (!(node->left == NULL || node->right == NULL)) {
        // has children

        if (node->left->eq->type == VALUE && node->eq->type == OPERATOR && node->right->eq->type == VALUE) {
            // childs are values and node is operator
            node->val = (char *) calloc(20, sizeof(char));


            if (node->eq->op_type == ADD) {
                // operation is adding

                node->eq->value = node->left->eq->value + node->right->eq->value;
                sprintf(node->val, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == SUB) {
                // operation is substractind
                node->eq->value = node->left->eq->value - node->right->eq->value;
                sprintf(node->val, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == MUL) {
                // operation is substractind
                node->eq->value = node->left->eq->value * node->right->eq->value;
                sprintf(node->val, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == DIV) {
                // operation is substractind
                if (node->right->eq->value == 0) printf(YELLOW "\n\nWARNING: ZERO DIVISION\n\n");
                node->eq->value = node->left->eq->value / node->right->eq->value;
                sprintf(node->val, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == POW) {
                // operation is substractind
                node->eq->value = pow(node->left->eq->value, node->right->eq->value);
                sprintf(node->val, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == LOG) {
                // operation is substractind
                if (log(node->left->eq->value) == 0) printf(YELLOW "\n\nWARNING: ZERO DIVISION\n\n");
                node->eq->value = log(node->right->eq->value) / log(node->left->eq->value);
                sprintf(node->val, "%lg", node->eq->value);
                    
            }
            
            node->eq->type = VALUE;
            node->eq->op_type = NONE_OP;

            node_Destroy(node->left);
            node_Destroy(node->right);
            
            node->left  = NULL;
            node->right = NULL;
            
            update_latex(tex_dmp, root, __LINE__, "after some maths :)", NULL);
            UPDATE_HTML(dmp, root, __LINE__, "simplifying", node);


        } else if (node->eq->type == OPERATOR && node->eq->op_type == MUL && (node->left->eq->value == 0  && node->left->eq->type  == VALUE ||
                                                                       node->right->eq->value == 0 && node->right->eq->type == VALUE)) {
            
            node->val = (char *) calloc(20, sizeof(char));
            node->eq->value = 0;
            sprintf(node->val, "0");

            node->eq->type = VALUE;
            node->eq->op_type = NONE_OP;

            node_Destroy(node->left);
            node_Destroy(node->right);

            node->left  = NULL;
            node->right = NULL;

            update_latex(tex_dmp, root, __LINE__, "after some maths :)", NULL);
            UPDATE_HTML(dmp, root, __LINE__, "simplifying", node);


        } else if (node->eq->type == OPERATOR &&    ((node->eq->op_type == MUL && (node->left->eq->value == 1  && node->left->eq->type   == VALUE ||
                                                                         node->right->eq->value == 1 && node->right->eq->type  == VALUE)) ||

                                                    (node->eq->op_type == ADD && (node->left->eq->value == 0  && node->left->eq->type   == VALUE || 
                                                                         node->right->eq->value == 0 && node->right->eq->type  == VALUE)) ||
                                                                        
                                                    (node->eq->op_type == SUB &&  node->right->eq->value == 0 && node->right->eq->type  == VALUE) ||
                                           
                                                    (node->eq->op_type == DIV && node->right->eq->value == 1 && node->right->eq->type  == VALUE)) ) {

            
            if ((node->eq->op_type == MUL && node->left->eq->value == 1) || (node->eq->op_type == ADD && node->left->eq->value == 0)) {

                if (node->parent != NULL) {

                    if (node->parent->right == node) {
                        Add_Branch(node->parent, node->right, RIGHT, dmp);
                    } else {
                        Add_Branch(node->parent, node->right, LEFT, dmp);
                    }

                } else {
                    root = node->right;
                }


            } else if ( (node->eq->op_type == MUL && node->right->eq->value == 1) || (node->eq->op_type == ADD && node->right->eq->value == 0) ||
                        (node->eq->op_type == SUB && node->right->eq->value == 0) || (node->eq->op_type == DIV && node->right->eq->value == 1)){

                if (node->parent != NULL) {

                    if (node->parent->right == node) {
                        Add_Branch(node->parent, node->left, RIGHT, dmp);
                    } else {
                        Add_Branch(node->parent, node->left, LEFT, dmp);
                    }
                    
                } else {
                    root = node->left;
                }
            }
            
            update_latex(tex_dmp, root, __LINE__, "Simplifying :)", NULL);
            UPDATE_HTML(dmp, root, __LINE__, "simplifying", node);

        } else if ( node->eq->type == OPERATOR && node->eq->op_type == LOG && node->left->eq->type == VALUE && node->right->eq->type == OPERATOR &&
                    node->right->eq->op_type == POW && node->right->left->eq->type == VALUE && node->right->left->eq->value == node->left->eq->value) {
            
            if (node->parent != NULL) {

                if (node->parent->right == node) {
                        Add_Branch(node->parent, node->right->right, RIGHT, dmp);
                    } else {
                        Add_Branch(node->parent, node->right->right, LEFT, dmp);
                    }
                
            } else {
                root = node->left;
            }
        }

        if (node->left != NULL)  Simplifier(root, node->left,  dmp, tex_dmp);
        if (node->right != NULL) Simplifier(root, node->right, dmp, tex_dmp);

    } 
}

Node *solve(Node *root, HTML_Dump *dmp, LATEX_Dump *tex_dmp) {

    update_latex(tex_dmp, root, __LINE__, "diff done", NULL);
    Node *root_copy = copy_tree(root, dmp);

    Simplifier(root, root, dmp, tex_dmp);

    while (!tree_Comp(root, root_copy)) {

        printf(BOLD_GREEN "\n\nSIMPLIFIED WITH SUCCESS\n\n" WHITE);

        root_copy = copy_tree(root, dmp);

        Simplifier(root, root, dmp, tex_dmp);

    }

    Simplifier(root, root, dmp, tex_dmp);
}

int main() {

    HTML_Dump *dmp = dmp_Init();

    char *data = read_file("save_file.txt");

    printf("<%s>", data);

    FileInput *file = FileInput_Init(data);

    Node *ans = Get_Grammar(file);
    Node *orig = copy_tree(ans, dmp);

    LATEX_Dump *latex_dmp = latex_dump_init(ans);

    update_latex(latex_dmp, ans);

    solve(ans, dmp, latex_dmp);

    printf(GREEN "\nDONE\n" WHITE);

    dmp_Close(dmp);
    latex_Close(latex_dmp, orig, ans);

}