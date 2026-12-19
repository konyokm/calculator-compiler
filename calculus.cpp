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
const int max_com_size =    64;
const int max_var_num =     10;
const char txt_name[] =     "backend_output.txt";

const char *in_func =       "in my shoes just to see";                      // in
const char *out_func =      "guess who's back";                             // out
const char *out_sign =      "back again";                                   // <<
const char *if_func =       "if you had one shot or one opportunity";       // if
const char *while_func =    "kinda feels like deja vu";                     // while
const char *var_func =      "my name is";                                   // var
const char *change_func =   "smack that";                                   // change

const char *equal_sign =    "chika-chika";                                  // =
const char *open_brakets =  "to seize";                                     // (
const char *close_brakets = "let it slip";                                  // )
const char *open_figure  =  "under the influence";                          // {
const char *close_figure  = "cleaning out my closet";                       // }
const char *EOL =           "FACK";                                         // ;
const char *stop_sign =     "i'm just playing ladies you know i love you";  // $

const char *plus_sign =     "summa-lumma";  // +
const char *minus_sign =    "-";            // -
const char *mul_sign =      "*";            // *
const char *div_sign  =     "/";            // /
const char *pow_sign  =     "^";            // ^


const char *in_func_reverse =       "in";                
const char *out_func_reverse =      "out";                          
const char *out_sign_reverse =      "<<";                               
const char *if_func_reverse =       "if";     
const char *while_func_reverse =    "while";                    
const char *var_func_reverse =      "var";                                  
const char *change_func_reverse =   "change";                                  

const char *equal_sign_reverse =    "=";                                
const char *open_brakets_reverse =  "(";                                    
const char *close_brakets_reverse = ")";                                 
const char *open_figure_reverse  =  "{";                      
const char *close_figure_reverse  = "}";                      
const char *EOL_reverse =           ";";                                      
const char *stop_sign_reverse =     "$"; 

const char *plus_sign_reverse =     "+";  
const char *minus_sign_reverse =    "-";            
const char *mul_sign_reverse =      "*";           
const char *div_sign_reverse  =     "/";           
const char *pow_sign_reverse  =     "^";           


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
Node *Get_Var_Init  (FileInput *file, Program* program);
Node *Get_Body      (FileInput *file, Program *program);
Node *Get_OUT       (FileInput *file, Program *program);
Node *Get_IN        (FileInput *file, Program *program);
Node *Get_IF        (FileInput *file, Program *program);
Node *Get_WHILE     (FileInput *file, Program *program);
Node *Get_change    (FileInput *file, Program *program);
Node *Get_Var       (FileInput *file, Program *program, bool init);

void SyntaxError    (FileInput *file, const char *expected);
void Simplifier     (Node *root, Node *node, HTML_Dump *dmp, LATEX_Dump *tex_dmp);
Node *solve         (Node *root, HTML_Dump *dmp, LATEX_Dump *tex_dmp);

Program     *Program_init   ();
bool        comp            (const char *buff, const char *ref, int ref_size, int offset);

//---------------------------------------------------------------------------------------------------------------

bool comp(const char *buff, const char *ref, int ref_size, int offset) {

    int size = strlen(ref);

    for(int i = 0; i < size; i++) {
        if (buff[i + offset] != ref[i]) {
            return false;
        }
    }

    return true;
}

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

    for (int i = 0; i < program->free; i++) {
        if (strcmp(program->variables[i]->val, name) == 0) {
            return program->variables[i];
        }
    }

    return NULL;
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

//-------------------------------------------------------------------------------------------------------------

Node *Get_OUT(FileInput *file, Program *program) {
    Skip_Spaces

    if (comp(file->str, out_func, 3, file->p)) {
        file->p += strlen(out_func);

        Equation *eq_out = Eq_Init(OPERATOR, OUT, 0, NONE_VAR);
        Node *out_node = node_Init(out_func, eq_out, 0);

        Skip_Spaces

        if (!comp(file->str, out_sign, 2, file->p)) SyntaxError(file, out_sign);
        file->p += strlen(out_sign);

        Skip_Spaces

        Node *var = NULL;

        if (comp(file->str, in_func, 2, file->p)) var = Get_IN(file, program);
        else var = Get_Sum(file, program);

        Skip_Spaces

        if (!comp(file->str, EOL, 2, file->p)) SyntaxError(file, EOL);
        file->p += strlen(EOL);

        Add_Branch(out_node, var, LEFT);

        return out_node;
    }
}

Node *Get_Var_Init(FileInput *file, Program *program) {
    if (comp(file->str, var_func, 3, file->p)) {
        file->p += strlen(var_func);

        Equation *eq_ans = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);
        Node *ans = node_Init(equal_sign, eq_ans);

        Skip_Spaces

        Node *var = Get_Var(file, program, true);
        if (var == NULL) SyntaxError(file, "Variable");

        Skip_Spaces

        if (!(comp(file->str, equal_sign, 1, file->p))) SyntaxError(file, equal_sign);
        file->p += strlen(equal_sign);

        Skip_Spaces

        Node *val = NULL;

        if (comp(file->str, in_func, 2, file->p)) val = Get_IN(file, program);
        else val = Get_Sum(file, program);

        if (val == NULL) SyntaxError(file, "Equation");

        solve(val, NULL, NULL);
        
        Skip_Spaces

        if (!(comp(file->str, EOL, 1, file->p))) SyntaxError(file, EOL);
        file->p += strlen(EOL);

        Skip_Spaces    

        Add_Branch(ans, var, LEFT);
        Add_Branch(ans, val, RIGHT);

        var->eq->value = val->eq->value;
        
        if (program->free == program->var_num) {
            program->variables = (Node **) realloc(program->variables, program->var_num * 2 * sizeof(Node *));
            program->var_num *= 2;
        }
        
        program->variables[program->free] = var;
        program->free++;

        return ans;

    }
}

Node *Get_IN(FileInput *file, Program *program) {

    if (comp(file->str, in_func, 2, file->p)) {
        file->p += strlen(in_func);
    
        Equation *eq = Eq_Init(OPERATOR, IN, 0, NONE_VAR);
        Node *node = node_Init(in_func, eq, 0);

        return node;

    }

}

Node *Get_IF(FileInput *file, Program *program) {
    if (comp(file->str, if_func, 2, file->p)) {
        file->p += strlen(if_func);

        Equation *eq_if = Eq_Init(OPERATOR, IF, 0, NONE_VAR);
        Node *node_if = node_Init(if_func, eq_if, 0);

        Skip_Spaces

        if (!comp(file->str, open_brakets, 1, file->p)) SyntaxError(file, open_brakets);
        file->p += strlen(open_brakets);

        Skip_Spaces

        Node *condition = Get_Sum(file, program);

        if (condition == NULL) SyntaxError(file, "Condition");

        solve(condition, NULL, NULL);
        
        Skip_Spaces

        if (!comp(file->str, close_brakets, 1, file->p)) SyntaxError(file, close_brakets);
        file->p += strlen(close_brakets);

        Skip_Spaces 

        if (!comp(file->str, open_figure, 1, file->p)) SyntaxError(file, open_figure);
        file->p += strlen(open_figure);

        Skip_Spaces

        Node *true_cond = Get_Body(file, program);
        if (true_cond == NULL) SyntaxError(file, "Expression");

        Skip_Spaces

        if (!comp(file->str, close_figure, 1, file->p)) SyntaxError(file, close_figure);
        file->p += strlen(close_figure);

        Skip_Spaces

        Add_Branch(node_if, condition, LEFT);
        Add_Branch(node_if, true_cond, RIGHT);

        return node_if;


    }
}

Node *Get_WHILE(FileInput *file, Program *program) {
    if (comp(file->str, while_func, 2, file->p)) {
        file->p += strlen(while_func);

        Equation *eq_while = Eq_Init(OPERATOR, WHILE, 0, NONE_VAR);
        Node *node_if = node_Init(while_func, eq_while, 0);

        Skip_Spaces

        if (!comp(file->str, open_brakets, 1, file->p)) SyntaxError(file, open_brakets);
        file->p += strlen(open_brakets);

        Skip_Spaces

        Node *condition = Get_Sum(file, program);

        if (condition == NULL) SyntaxError(file, "Condition");

        solve(condition, NULL, NULL);
        
        Skip_Spaces

        if (!comp(file->str, close_brakets, 1, file->p)) SyntaxError(file, close_brakets);
        file->p += strlen(close_brakets);

        Skip_Spaces 

        if (!comp(file->str, open_figure, 1, file->p)) SyntaxError(file, open_figure);
        file->p += strlen(open_figure);

        Skip_Spaces

        Node *true_cond = Get_Body(file, program);
        if (true_cond == NULL) SyntaxError(file, "Expression");

        Skip_Spaces

        if (!comp(file->str, close_figure, 1, file->p)) SyntaxError(file, close_figure);
        file->p += strlen(close_figure);

        Skip_Spaces

        Add_Branch(node_if, condition, LEFT);
        Add_Branch(node_if, true_cond, RIGHT);

        return node_if;


    }
}

Node *Get_Var(FileInput *file, Program *program, bool init = false) {

    

    Equation *eq = Eq_Init(VARIABLE, NONE_OP, 0, OTHER);
    Node *ans = node_Init("0", eq, 0);

    char *name = (char *) calloc(max_com_size, sizeof(char));
    int i = 0;    

    bool was_var = false;

    if ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z') {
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

    ans->val = name;

    if (was_var == false) return NULL;

    Node *var_orig = Find_var(program, name);

    if (var_orig == NULL && init == false) {
        printf(RED "UNKWNOWN VARIABLE: <%s>" WHITE, name);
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
    Node *val = node_Init(pow_sign, eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (comp(file->str, pow_sign, 1, file->p)) {

        was_sum = true;

        int op = sym;
        file->p += strlen(pow_sign);
        
        Skip_Spaces

        Node *val2 = Get_Brackets(file, program);
        
        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, "Expression");

        char *buff = (char *) calloc(max_com_size, sizeof(char));
        sprintf(buff, "%s", pow_sign);

        
        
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
        val = node_Init(pow_sign, eq, 0);
        i++;

    }

    if (was_sum) {
        Add_Branch(ans, val1, LEFT,  NULL);
        return ans;
    }

    return val1;
}

Node *Get_Brackets(FileInput *file, Program *program) {

    if (comp(file->str, open_brakets, 1, file->p)) {
        
        file->p += strlen(open_brakets);
    
        Skip_Spaces

        Node *val = Get_Sum(file, program);
        
        Skip_Spaces
        
        if (!comp(file->str, close_brakets, 1, file->p)) SyntaxError(file, close_brakets);
        file->p += strlen(close_brakets);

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
    

    while (comp(file->str, mul_sign, 1, file->p) || comp(file->str, div_sign, 1, file->p)) {

        was_sum = true;

        const char *op = NULL;
        
        if (comp(file->str, mul_sign, 1, file->p)) {file->p += strlen(mul_sign); op = mul_sign;}
        else {file->p += strlen(div_sign); op = div_sign;}
        
        Skip_Spaces

        Node *val2 = Get_Pow(file, program);
        
        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, "Expression");

        char *buff = (char *) calloc(max_com_size, sizeof(char));

        if (op = mul_sign) {
            sprintf(buff, mul_sign);

        } else {
            sprintf(buff, div_sign);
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
    
    Skip_Spaces

    while (comp(file->str, plus_sign, 1, file->p) || comp(file->str, minus_sign, 1, file->p)) {

        Skip_Spaces

        was_sum = true;

        const char *op = NULL;

        if (comp(file->str, plus_sign, 1, file->p)) {file->p += strlen(plus_sign); op = plus_sign;}
        else {file->p += strlen(minus_sign); op = minus_sign;}


        Skip_Spaces

        Node *val2 = Get_Mul(file, program);

        Skip_Spaces

        if (val2 == NULL) SyntaxError(file, "Expression");

        char *buff = (char *) calloc(max_com_size, sizeof(char));

        if (op == plus_sign) {
            sprintf(buff, plus_sign);

        } else {
            sprintf(buff, minus_sign);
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

Node *Get_change(FileInput *file, Program *program) {
if (comp(file->str, change_func, 6, file->p)) {
        file->p += strlen(change_func);

        Equation *eq_ans = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);
        Node *ans = node_Init(equal_sign, eq_ans);

        Skip_Spaces

        Node *var = Get_Var(file, program, false);
        if (var == NULL) SyntaxError(file, "Variable");

        Skip_Spaces

        if (!comp(file->str, equal_sign, 1, file->p)) SyntaxError(file, equal_sign);
        file->p += strlen(equal_sign);

        Skip_Spaces
        
        Node *val = NULL;

        if (comp(file->str, in_func, 2, file->p)) val = Get_IN(file, program);
        else val = Get_Sum(file, program);

        if (val == NULL) SyntaxError(file, "Equation");

        solve(val, NULL, NULL);
        
        Skip_Spaces

        if (!comp(file->str, EOL, 1, file->p)) SyntaxError(file, EOL);
        file->p += strlen(EOL);

        Skip_Spaces    

        Add_Branch(ans, var, LEFT);
        Add_Branch(ans, val, RIGHT);

        var->eq->value = val->eq->value;
        
        if (program->free == program->var_num) {
            program->variables = (Node **) realloc(program->variables, program->var_num * 2 * sizeof(Node *));
            program->var_num *= 2;
        }
        
        program->variables[program->free] = var;
        program->free++;

        return ans;

    }
}

Node *Get_Grammar(FileInput *file) {

    Program *program = Program_init();

    Equation *Program_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Program_node = node_Init("main", Program_eq, 0);


    Skip_Spaces
    
    Equation *Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Variables_node = node_Init("Variables", Variables_eq, 0); 

    Add_Branch(Program_node, Variables_node, LEFT);
    
    Node *Variables_prev = NULL;

    int i = 0;

    while (comp(file->str, var_func, 3, file->p)) {

        if (i == 0) {
            Node *temp = Get_Var_Init(file, program);
            Add_Branch(Variables_node, temp, LEFT);
            Variables_prev = Variables_node;

        } else {
            Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Variables_node = node_Init("CONDUCTOR", Variables_eq, 0); 
            
            Node *temp = Get_Var_Init(file, program);

            Add_Branch(Variables_prev, Variables_node, RIGHT);
            Add_Branch(Variables_node, temp, LEFT);
            

            Variables_prev = Variables_node;
        }

        i++;
    
    }

    Skip_Spaces

    Add_Branch(Program_node, Get_Body(file, program), RIGHT);

    Skip_Spaces


    if (!comp(file->str, stop_sign, 1, file->p)) {
        SyntaxError(file, stop_sign);
    }
    

    file->p++;


    return Program_node;
}

Node *Get_Body(FileInput *file, Program *program) {

    Skip_Spaces
    
    Equation *Body_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Body_node = node_Init("Body", Body_eq, 0); 
    Node *Body_orig = Body_node;
    
    Node *Body_prev = NULL;

    int i = 0;

    while (comp(file->str, if_func, 2, file->p) || comp(file->str, out_func, 3, file->p) || 
          comp(file->str, change_func, 6, file->p) || comp(file->str, while_func, 3, file->p)) {
        if (i == 0) {
            Node *temp = NULL;
            
            Skip_Spaces

            if (comp(file->str, if_func, 2, file->p)) temp = Get_IF(file, program);
            else if (comp(file->str, change_func, 6, file->p)) temp = Get_change(file, program);
            else if (comp(file->str, while_func, 6, file->p)) temp = Get_WHILE(file, program);
            else temp = Get_OUT(file, program);
            
            Skip_Spaces

            Add_Branch(Body_orig, temp, LEFT);
            Body_prev = Body_orig;

        } else {
            Body_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Body_node = node_Init("CONDUCTOR", Body_eq, 0); 
            
            Node *temp = NULL;
            
            Skip_Spaces
            
            if (comp(file->str, if_func, 2, file->p)) temp = Get_IF(file, program);
            else if (comp(file->str, change_func, 6, file->p)) temp = Get_change(file, program);
            else temp = Get_OUT(file, program);
            
            Skip_Spaces

            Add_Branch(Body_prev, Body_node, RIGHT);
            Add_Branch(Body_node, temp,      LEFT);
            

            Body_prev = Body_node;
        }

        i++;
    
    }

    Skip_Spaces

    return Body_orig;
    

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

//--------------------------------------------------------------------------------------------------------------------------------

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
            
            char *buff = (char *) calloc(max_com_size, sizeof(char));


            if (node->eq->op_type == ADD) {
                // operation is adding

                node->eq->value = node->left->eq->value + node->right->eq->value;
                sprintf(buff, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == SUB) {
                // operation is substractind
                node->eq->value = node->left->eq->value - node->right->eq->value;
                sprintf(buff, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == MUL) {
                // operation is substractind
                node->eq->value = node->left->eq->value * node->right->eq->value;
                sprintf(buff, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == DIV) {
                // operation is substractind
                if (node->right->eq->value == 0) printf(YELLOW "\n\nWARNING: ZERO DIVISION\n\n");
                node->eq->value = node->left->eq->value / node->right->eq->value;
                sprintf(buff, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == POW) {
                // operation is substractind
                node->eq->value = pow(node->left->eq->value, node->right->eq->value);
                sprintf(buff, "%lg", node->eq->value);
                    
            } else if (node->eq->op_type == LOG) {
                // operation is substractind
                if (log(node->left->eq->value) == 0) printf(YELLOW "\n\nWARNING: ZERO DIVISION\n\n");
                node->eq->value = log(node->right->eq->value) / log(node->left->eq->value);
                sprintf(buff, "%lg", node->eq->value);
                    
            }

            node->val = buff;
            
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
            
            char *buff = (char *) calloc(max_com_size, sizeof(char));
            node->eq->value = 0;
            sprintf(buff, "0");

            node->val = buff;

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

void create_tree_txt(Node *root, FILE *fp) {

    fprintf(fp, " { ");


    fprintf(fp, "<");
    if (strcmp(root->val, in_func) == 0) {
        fprintf(fp, in_func_reverse);

    } else if (strcmp(root->val, out_func) == 0) {
        fprintf(fp, out_func_reverse);

    } else if (strcmp(root->val, out_sign) == 0) {
        fprintf(fp, out_sign_reverse);

    } else if (strcmp(root->val, if_func) == 0) {
        fprintf(fp, if_func_reverse);

    } else if (strcmp(root->val, while_func) == 0) {
        fprintf(fp, while_func_reverse);

    } else if (strcmp(root->val, var_func) == 0) {
        fprintf(fp, var_func_reverse);

    } else if (strcmp(root->val, equal_sign) == 0) {
        fprintf(fp, equal_sign_reverse);

    } else if (strcmp(root->val, open_brakets) == 0) {
        fprintf(fp, open_brakets_reverse);

    } else if (strcmp(root->val, close_brakets) == 0) {
        fprintf(fp, close_brakets_reverse);

    } else if (strcmp(root->val, open_figure) == 0) {
        fprintf(fp, open_figure_reverse);

    } else if (strcmp(root->val, close_figure) == 0) {
        fprintf(fp, close_figure_reverse);

    } else if (strcmp(root->val, EOL) == 0) {
        fprintf(fp, EOL_reverse);

    } else if (strcmp(root->val, stop_sign) == 0) {
        fprintf(fp, stop_sign_reverse);

    } else if (strcmp(root->val, plus_sign) == 0) {
        fprintf(fp, plus_sign_reverse);

    } else if (strcmp(root->val, minus_sign) == 0) {
        fprintf(fp, minus_sign_reverse);

    } else if (strcmp(root->val, mul_sign) == 0) {
        fprintf(fp, mul_sign_reverse);

    } else if (strcmp(root->val, div_sign) == 0) {
        fprintf(fp, div_sign_reverse);

    } else if (strcmp(root->val, pow_sign) == 0) {
        fprintf(fp, pow_sign_reverse);

    } else if (root->eq->type != OPERATOR) {
        fprintf(fp, "%s", root->val);

    } else {
        printf(RED "\n\nUNKWNOWN NODE: <%s>\n\n" WHITE, root->val);
        abort();

    }

    fprintf(fp, ">");


    if (root->left  != NULL) create_tree_txt(root->left,  fp);
    if (root->right != NULL) create_tree_txt(root->right, fp);

    
    fprintf(fp, " } ");
}

int main() {

    HTML_Dump *dmp = dmp_Init();

    char *data = read_file("save_file.txt");

    printf("<%s>", data);

    FileInput *file = FileInput_Init(data);

    Node *ans = Get_Grammar(file);

    update_html(dmp, ans);
    
    FILE *fp = fopen(txt_name, "w");

    if (fp == NULL) perror(RED "\n\nUNABLE TO OPEN FILE\n\n" WHITE);

    create_tree_txt(ans, fp);

    printf(GREEN "\nDONE\n" WHITE);

    // dmp_Close(dmp);
    // latex_Close(latex_dmp, orig, ans);

}