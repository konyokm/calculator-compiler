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

#define sym file->str[file->p] 

#define Skip_Spaces while (isspace(sym)) {\
                        file->p++;\
                    }

struct Variable_ass {
    int         mem_pointer;
    const char  *name;  
    bool        inited;
};

struct Assembly {
    Variable_ass **vars;
    int          amount;
    int          i;
};

struct Function {
    Node *func_root;

    int label;

    int param_num;
    int var_num;
    int free;
    Node **vars;
};

struct Program {
    Function    **Function;

    int         num_funcs;
    int         free;
    int         jmp_amount;
};

struct FileInput {
    const char  *str; 
    int         p;
};



const char *input_file =    "backend_output.txt";
const char *output_file =   "C:\\Users\\makskuni\\Documents\\Cprojects\\processro\\read.txt";

Node            *Get_word               (FileInput *file, Assembly *ass, Program *program);
Node            *Get_node               (FileInput *file, Assembly *ass, Program *program);
Node            *Get_Tree               (FileInput *file, Assembly *ass, Program *program);
bool            comp                    (FileInput *file, const char *ref);
void            SyntaxError             (FileInput *file, const char *expected);
Function        *Function_Init          (Node *root);
int             in                      (Node **arr, char *name, int arr_size);
char            *read_file              (const char *filename);
Variable_ass    *Variable_Init          (const char *name, int pointer);
FileInput       *FileInput_Init         (const char *str);
bool            is_Var                  (char *name);
Assembly        *Assembly_Init          ();
Program         *Program_Init           ();
void            Add_Var                 (Assembly *ass, Variable_ass *var);
int             in_Ass                  (Assembly *ass, Node *node);
void            Add_Func                (Program *prog, Function *func);
Function        *find_func              (Program *program, Node *node);
void            Add_Var_to_Func         (Function *func, Node *node);
void            print_call              (FILE *fp, Node *node, Assembly *ass, Program *program);
void            print_def               (FILE *fp, Node *node, Assembly *ass, Program *program);
void            print_while             (FILE *fp, Node *node, Assembly *ass, Program *program);
void            print_if                (FILE *fp, Node *node, Assembly *ass, Program *program);
void            transfer_to_assembler   (FILE *fp, Node *node, Assembly *ass, Program *program);
void            load_values             (FILE *fp, Node *node, Assembly *ass, Program *program);

//---------------------------------------------------------------------------------------------------

int in(Node **arr, const char *name, int arr_size) {

    for (int i = 0; i < arr_size; i++) {
        
        printf("|%s| !-----! |%s|\n", arr[i]->val, name[0] == '*' || name[0] == '&' ? name + 1 : name);
    }

    for (int i = 0; i < arr_size; i++) {

        if (strcmp(arr[i]->val, name[0] == '*' || name[0] == '&' ? name + 1 : name) == 0) return i;
    }

    return -1;
}

Function *find_func(Program *program, Node *node) {

    if (node->val[0] != '?') {
        char *temp = (char *) calloc(max_str_len, sizeof(char));

        for (int i = 0; i < program->free; i++) {
            sprintf(temp, "?%s?", node->val);

            if (strcmp(temp, program->Function[i]->func_root->val) == 0) {
                free(temp);
                return program->Function[i];
            }

            temp = (char *) realloc(temp, max_str_len * sizeof(char));
        }

        free(temp);
        return NULL;

    } else {
        for (int i = 0; i < program->free; i++) {

            if (strcmp(node->val, program->Function[i]->func_root->val) == 0) {
                return program->Function[i];
            }
        }

        return NULL;
    }
}

int in_Ass(Assembly *ass, Node *node) {

    for (int i = 0; i < ass->i; i++) {
        if (strcmp(ass->vars[i]->name, node->val) == 0) {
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

bool is_Var(char *name) {
    if (!(strcmp(name, in_func_reverse) == 0)    && !(strcmp(name, out_func_reverse) == 0)     && !(strcmp(name, if_func_reverse) == 0) && 
        !(strcmp(name, while_func_reverse) == 0) && !(strcmp(name, plus_sign_reverse) == 0)    && !(strcmp(name, minus_sign_reverse) == 0) && 
        !(strcmp(name, equal_sign_reverse) == 0) && !(strcmp(name, mul_sign_reverse) == 0)     && !(strcmp(name, div_sign_reverse) == 0) && 
        !(strcmp(name, pow_sign_reverse) == 0)   && !(strcmp(name, conductor) == 0)            && !(strcmp(name, main_conductor) == 0) && 
        !(strcmp(name, variables) == 0)          && !(strcmp(name, body) == 0)                 && !(strcmp(name, equal_compare_reverse) == 0) &&
        !(strcmp(name, less_equal_reverse) == 0) && !(strcmp(name, bigger_equal_reverse) == 0) && !(strcmp(name, less_reverse) == 0) && 
        !(strcmp(name, bigger_reverse) == 0)     && !(strcmp(name, ret_reverse) == 0)          && !(strcmp(name, arguments) == 0)) {

        return true;
    }

    return false;
}

Node *Get_word(FileInput *file, Assembly *ass, Program *program) {

    

    Equation *eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *ans = node_Init("0", eq, 0);

    char *name = (char *) calloc(max_com_size, sizeof(char));
    int i = 0;    


    

    static int var_index =      0;
    static int var_num =        0;
    static int var_size =       2;
    static Node **var_names =   (Node **) calloc(var_size, sizeof(Node *));

    if (comp(file, pointer_sign_reverse)) {
        name[i] = sym;
        i++;
        file->p += strlen(pointer_sign_reverse);
        ans->eq->variable = POINTER;
        Skip_Spaces

    } else if (comp(file, value_sign_reverse)) {
        name[i] = sym;
        i++;
        file->p += strlen(value_sign_reverse);
        ans->eq->variable = VALUE_P;
        Skip_Spaces

    } else if (sym == '?') {
        name[i] = sym;
        i++;
        file->p += strlen(value_sign_reverse);
        ans->eq->variable = VALUE_P;
        Skip_Spaces
        
    } else {
        ans->eq->variable = OTHER;
        Skip_Spaces
    }

    

    while ( 'A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || sym == '?' ||'0' <= sym && sym <= '9'  || sym == '_' ||
            comp(file, minus_sign_reverse)      || comp(file, equal_sign_reverse)       || comp(file, mul_sign_reverse) ||
            comp(file, mul_sign_reverse)        || comp(file, div_sign_reverse)         || comp(file, pow_sign_reverse) ||
            comp(file, plus_sign_reverse)       || comp(file, equal_compare_reverse)    || comp(file, less_equal_reverse) ||
            comp(file, bigger_equal_reverse)    || comp(file, less_reverse)             || comp(file, bigger_reverse) ||
            comp(file, ret_reverse)) {

        name[i] = sym;
        file->p++;
        i++;
    }

    ans->val = name;


    if ('0' <= name[0] && name[0] <= '9') {
        ans->eq->type = VALUE;
        ans->eq->value = atof(name);

    } else if (is_Var(name) || name[0] == '&' || name[0] == '*')  {
        
        ans->eq->type = VARIABLE;
        
        if (in_Ass(ass, ans) == -1) {
            Variable_ass *var = Variable_Init(name, ass->i);
            Add_Var(ass, var);
            
        }

        int pos = in(var_names, ans->val, var_num);

        
        if (pos == -1) {
            var_names[var_num] = ans;
            ans->eq->value = var_index;
            var_index++;
            var_num++;

            if (var_num == var_size) {
                var_names = (Node **) realloc(var_names, 2 * var_size * sizeof(Node *));
                assert(var_names);
                var_size *= 2;
            }


        } else {   
            ans->eq->value = var_names[pos]->eq->value;
        }
        
    }

    if (name[0] == '?') {
        ans->eq->type = FUNCTION;
        ans->eq->variable = OTHER;
        
        Function *func = Function_Init(ans);
        func->func_root = ans;
        Add_Func(program, func);

        var_size = 2;
        var_names = (Node **) realloc(var_names, var_size * sizeof(Node *));
        var_num = 0;
    }

    


    // Node_dump(ans);


    return ans;

}

Node *Get_node(FileInput *file, Assembly *ass, Program *program) {

    Skip_Spaces


    if (comp(file, "nill")) {
        file->p += 4;
        return NULL;
    }

    Skip_Spaces

    Node *ans = Get_word(file, ass, program);

    Skip_Spaces

if (ans != NULL) {

    Skip_Spaces

    file->p++;

    Skip_Spaces

    Node *node1 = Get_node(file, ass, program);

    file->p++;

    Skip_Spaces

    file->p++;

    Skip_Spaces


    Node *node2 = Get_node(file, ass, program);

    Skip_Spaces

    file->p++;

    Skip_Spaces

    if (node1 != NULL) Add_Branch(ans, node1, LEFT);
    if (node2 != NULL) Add_Branch(ans, node2, RIGHT);

    return ans;
}
}

Node *Get_Tree(FileInput *file, Assembly *ass, Program *program) {

    Skip_Spaces

    file->p++;

    Skip_Spaces

    Node *ans = Get_node(file, ass, program);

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

Program *Program_Init() {
    Program *ans = (Program *) calloc(1, sizeof(Program));

    ans->num_funcs =    2;
    ans->free =         0;
    ans->jmp_amount =   0;
    ans->Function   =   (Function **) calloc(ans->num_funcs, sizeof(Function *));

    return ans;
}

Function *Function_Init(Node *root) {
    Function *ans = (Function *) calloc(1, sizeof(Function));

    ans->free = 0;
    ans->func_root = root;
    ans->param_num = 2;
    ans->label = 0;
    ans->vars = (Node **) calloc(ans->param_num, sizeof(Node *));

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

void Add_Var_to_Func(Function *func, Node *node) {

    if (node->left  != NULL) Add_Var_to_Func(func, node->left);
    if (node->right != NULL) Add_Var_to_Func(func, node->right);

    // if (func->free > 0) {Node_dump(func->vars[func->free - 1]); printf(GREEN "\n\n\n\n%s - %d\n" WHITE, node->val, func->free);}

    if (node->eq->type == VARIABLE) {
        func->vars[func->free] = node;
        func->free++;

        if (func->free == func->var_num) {
            func->vars = (Node **) realloc(func->vars, 2 * func->var_num * sizeof(Node *));
            func->var_num *= 2;
        }
    }
}

void Add_Func(Program *prog, Function *func) {
    if (prog->free <= prog->num_funcs) {
        prog->Function = (Function **) realloc(prog->Function, 2 * prog->num_funcs * sizeof(Function *));
        if (prog->Function == NULL) perror("\n\nUNABLE TO REALLOC\n\n");
        prog->num_funcs *= 2;
    }

    prog->Function[prog->free] = func;
    prog->free++;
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

void print_if(FILE *fp, Node *node, Assembly *ass, Program *program) {
    program->jmp_amount += 1;
    int jump = program->jmp_amount;

    transfer_to_assembler(fp, node->left->left, ass, program);
    transfer_to_assembler(fp, node->left->right,  ass, program);


    if (strcmp(node->left->val, equal_compare_reverse) == 0) {
        fprintf(fp, "JMPE %d\n", 2 * jump);

    } else if (strcmp(node->left->val, less_equal_reverse) == 0) {
        fprintf(fp, "JMPAE %d\n", 2 * jump);

    } else if (strcmp(node->left->val, bigger_equal_reverse) == 0) {
        fprintf(fp, "JMPBE %d\n", 2 * jump);
        
    } else if (strcmp(node->left->val, less_reverse) == 0) {
        fprintf(fp, "JMPA %d\n", 2 * jump);
        
    } else if (strcmp(node->left->val, bigger_reverse) == 0) {
        fprintf(fp, "JMPB %d\n", 2 * jump);
        
    }

    fprintf(fp, "JMP %d\n", 2 * jump + 1);

    fprintf(fp, ":%d\n", 2 * jump);
    transfer_to_assembler(fp, node->right, ass, program);

    fprintf(fp, ":%d\n\n", 2 * jump + 1);
}

void print_while(FILE *fp, Node *node, Assembly *ass, Program *program) {
    program->jmp_amount += 1;
    int jump = program->jmp_amount;

   
    fprintf(fp, "\n\n\n\n");
    
    
    fprintf(fp, "JMP %d\n", 2 * jump + 1);
    fprintf(fp, ":%d\n", 2 * jump);
    transfer_to_assembler(fp, node->right, ass, program);

    fprintf(fp, ":%d\n", 2 * jump + 1);

    transfer_to_assembler(fp, node->left->left, ass, program);
    transfer_to_assembler(fp, node->left->right, ass, program);
    
    if (strcmp(node->left->val, equal_compare_reverse) == 0) {
        fprintf(fp, "JMPE %d\n", 2 * jump);

    } else if (strcmp(node->left->val, less_equal_reverse) == 0) {
        fprintf(fp, "JMPAE %d\n", 2 * jump);

    } else if (strcmp(node->left->val, bigger_equal_reverse) == 0) {
        fprintf(fp, "JMPBE %d\n", 2 * jump);
        
    } else if (strcmp(node->left->val, less_reverse) == 0) {
        fprintf(fp, "JMPA %d\n", 2 * jump);
        
    } else if (strcmp(node->left->val, bigger_reverse) == 0) {
        fprintf(fp, "JMPB %d\n", 2 * jump);
        
    } else {
        printf(RED "\n\nUNKNOWN OPERATOR: %s\n\n" WHITE, node->left->val);
    }
    
    fprintf(fp, "\n\n\n\n");

    
}

void print_call(FILE *fp, Node *node, Assembly *ass, Program *program) {

    transfer_to_assembler(fp, node->left, ass, program);

    printf("\n\n\n\n\n%s\n", node->val);
    for (int i = 0; i < program->free; i++) {
        printf("%s\n", program->Function[i]->func_root->val);
    }
    Function *func = find_func(program, node);
    // Node_dump(func->func_root);
    assert(func);
    fprintf(fp, "CALL %d\n", func->label * 2);

}

void print_def(FILE *fp, Node *node, Assembly *ass, Program *program) {

    // printf("%d\n", program->jmp_amount * 2);
    Function *func = find_func(program, node);
    assert(func);
    fprintf(fp, ":%d\n", func->label * 2);

}

void load_values(FILE *fp, Node *node, Assembly *ass, Program *program) {
    
    if (node->right != NULL) transfer_to_assembler(fp, node->right, ass, program);

    fprintf(fp, "PUSH %lg\n", node->left->eq->value);
    fprintf(fp, "POP b\n");
    fprintf(fp, "POPm [b]\n\n");
}

void transfer_to_assembler(FILE *fp, Node *node, Assembly *ass, Program *program) {

    // printf("(%d)", program->jmp_amount);
    // if (node->eq->type == VARIABLE) Node_dump(node);
    // Function *func = find_func(program, node);
    // if (func != NULL) printf("%s\n", node->val);
    
    if (strcmp(node->val, out_func_reverse) == 0) {

        if (node->left->eq->type == VARIABLE && node->left->left == NULL) {
            fprintf(fp, "PUSH %lg\n", node->left->eq->value);
            fprintf(fp, "POP c\n");
            fprintf(fp, "PUSHm [c]\n");
            fprintf(fp, "OUT\n\n");

        } else if (node->left->eq->type == VARIABLE) {
            transfer_to_assembler(fp, node->left, ass, program);
            fprintf(fp, "OUT\n\n");
        
        } else {
            transfer_to_assembler(fp, node->left, ass, program);
            fprintf(fp, "OUT\n\n");

        }

    } else if (strcmp(node->val, ret_reverse) == 0) {
        transfer_to_assembler(fp, node->left, ass, program);
        fprintf(fp, "RET\n\n");

    } else if (node->eq->type == FUNCTION) {
        print_def(fp, node, ass, program);
        transfer_to_assembler(fp, node->left, ass, program);
        transfer_to_assembler(fp, node->right, ass, program);

    } else if ( node->eq->type == CONDUCTOR && strcmp(node->val, variables) == 0 && 
                node->left != NULL) {
        load_values(fp, node, ass, program);

    } else if (strcmp(node->val, in_func_reverse) == 0) {
        fprintf(fp, "IN\n\n");

    } else if (strcmp(node->val, if_func_reverse) == 0) {
        print_if(fp, node, ass, program);

    } else if (strcmp(node->val, while_func_reverse) == 0) {
        print_while(fp, node, ass, program);

    } else if (strcmp(node->val, plus_sign_reverse) == 0) {
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass, program);
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass, program);
        fprintf(fp, "ADD\n\n");

    } else if (strcmp(node->val, minus_sign_reverse) == 0) {
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass, program);
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass, program);
        fprintf(fp, "SUB\n\n");

    } else if (strcmp(node->val, mul_sign_reverse) == 0) {
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass, program);
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass, program);
        fprintf(fp, "MULT\n\n");

    } else if (strcmp(node->val, div_sign_reverse) == 0) {
        if (node->right != NULL)  transfer_to_assembler(fp, node->right, ass, program);
        if (node->left  != NULL)  transfer_to_assembler(fp, node->left,  ass, program);
        fprintf(fp, "DIV\n\n");

    } else if (strcmp(node->val, pow_sign_reverse) == 0) {
        if (node->left != NULL)   transfer_to_assembler(fp, node->left,  ass, program);
        if (node->right  != NULL) transfer_to_assembler(fp, node->right,  ass, program);
        fprintf(fp, "POW\n\n");

    } else if (strcmp(node->val, equal_sign_reverse) == 0) {
        if (node->right != NULL) transfer_to_assembler(fp, node->right, ass, program);
        
        switch (node->left->eq->variable) {
            case OTHER:
                fprintf(fp, "PUSH %lg\n", node->left->eq->value);
                fprintf(fp, "POP a\n");
                fprintf(fp, "POPm [a]\n\n");
                break;

            case POINTER:
                fprintf(fp, "POPm %lg\n", node->eq->value);
                printf("\n\n\n\n\nmeow\n\n\n");
                break;

            case VALUE_P:
                fprintf(fp, "PUSH %lg\n", node->eq->value);
                fprintf(fp, "POP b\n");
                fprintf(fp, "PUSHm [b]\n\n");
                fprintf(fp, "POP b\n");
                fprintf(fp, "POPm [b]\n\n");
                printf("\n\n\n\n\rufff\n\n\n");
                break;

            default:
                printf("UNKWNOWN case: %d", node->left->eq->variable);
                break;

        }


    } else if (node->eq->type == VARIABLE && node->left != NULL) {
        print_call(fp, node, ass, program);

    } else if (node->eq->type == VARIABLE && node->eq->variable == POINTER) {
        fprintf(fp, "PUSH %lg\n", node->eq->value);
        printf("\n\n\n\n\nmeow\n\n\n");

    } else if (node->eq->type == VARIABLE && node->eq->variable == VALUE_P) {
        fprintf(fp, "PUSH %lg\n", node->eq->value);
        fprintf(fp, "POP d\n");
        fprintf(fp, "PUSHm [d]\n\n");
        fprintf(fp, "POP d\n");
        fprintf(fp, "PUSHm [d]\n\n");
        printf("\n\n\n\n\rufff\n\n\n");

    } else if (node->eq->type == VARIABLE) {
        fprintf(fp, "PUSH %lg\n", node->eq->value);
        fprintf(fp, "POP b\n");
        fprintf(fp, "PUSHm [b]\n\n");

    } else if (node->eq->type == VALUE) {
        fprintf(fp, "PUSH %lg\n", node->eq->value);

    } else if (node->eq->type == CONDUCTOR) {
        if (node->left !=  NULL) transfer_to_assembler(fp, node->left,  ass, program);
        if (node->right != NULL) transfer_to_assembler(fp, node->right, ass, program);
        
    } else {
        printf(RED "\n\nUNKWOWN NODE:\n" WHITE);
        Node_dump(node);
    }

    

}

//-------------------------------------------------------------------------------------

int main() {

    HTML_Dump *dmp = dmp_Init();
    Assembly *ass = Assembly_Init();
    Program *program = Program_Init();

    char *data = read_file(input_file);

    printf("<%s>", data);

    FileInput *file = FileInput_Init(data);
    printf(GREEN "\n\nREAD_FILE\n\n" WHITE);



    Node *ans = Get_Tree(file, ass, program);
    printf(GREEN "\n\nBUILD_TREE\n\n" WHITE);
    assert(ans != NULL);

    update_html(dmp, ans);
    printf(GREEN "\n\nDUMPED_TREE\n\n" WHITE);

    FILE *fp = fopen(output_file, "w");
    if (fp == NULL) perror(RED "\n\nUNABLE TO OPEN FILE\n\n" WHITE);

    Equation *eq_main = Eq_Init(FUNCTION, NONE_OP, 0, NONE_VAR);
    Node *main_node_copy = node_Init("main", eq_main);


    

    Function *main_func = find_func(program, main_node_copy);
    if (main_func == NULL) {
        printf(RED "\n\nNO MAIN FUNCTION\n\n" WHITE);
        abort();
    }


    main_func->label = 0;
    
    for (int i = 0; i < program->free; i++) {
        if (program->Function[i] != main_func) program->Function[i]->label = i + 1;
    }
    program->jmp_amount = program->free;

    // for (int i = 0; i < program->free; i++) {
    //     printf("<%s>\n", program->Function[i]->func_root->val);
    //     Add_Var_to_Func(program->Function[i], program->Function[i]->func_root);
    // }

    // for (int i = 0; i < program->free; i++) {
    //     link_vars(program->Function[i]);
    // }

    fprintf(fp, "CALL 0\n");
    transfer_to_assembler(fp, main_func->func_root, ass, program);
    fprintf(fp, "HLT\n");


    for (int i = 0; i < program->free; i++) {
        if (program->Function[i] != main_func) transfer_to_assembler(fp, program->Function[i]->func_root, ass, program);
    }

    
    printf(GREEN "\n\nTRANSFERED\n\n" WHITE);

}


