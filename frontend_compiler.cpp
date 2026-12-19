#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include "compiler.h"

// #define ONDEBUG
#define HTML

#define sym file->token[file->p]->name[token_i] 

#define Skip_Spaces while (isspace(sym)) {\
                        file->p++;\
                    }


#define LINE printf("%d\n", __LINE__);

#define PRINT_NEXT_WORD     char temp_str[60] = {};                         \
                            sscanf(file->token->name + file->p, "%s", temp_str);    \
                            printf("\n(%s)\n", temp_str);

struct Program {
    Node        **variables;
    const char  *name;

    int         argument_num;

    int         var_num;
    int         free;
};

struct FileInput {
    Token  **token; 
    int    p;
};

struct Lexer {
    Token   **arr;
    int     arr_size;
    int     free;
};

struct Functions {
    Program     **programs; 

    int         program_num;
    int         free;
};

Node *Get_Grammar   (FileInput *file);
Node *Get_Number    (FileInput *file);
Node *Get_Func      (FileInput *file, Program *program, Functions *funcs);
Node *Get_Condition (FileInput *file, Program *program, Functions *funcs);
Node *Get_Sum       (FileInput *file, Program *program, Functions *funcs);
Node *Get_Mul       (FileInput *file, Program *program, Functions *funcs);
Node *Get_Brackets  (FileInput *file, Program *program, Functions *funcs);
Node *Get_Var_Init  (FileInput *file, Program *program, Functions *funcs);
Node *Get_Body      (FileInput *file, Program *program, Functions *funcs);
Node *Get_OUT       (FileInput *file, Program *program, Functions *funcs);
Node *Get_IF        (FileInput *file, Program *program, Functions *funcs);
Node *Get_WHILE     (FileInput *file, Program *program, Functions *funcs);
Node *Get_change    (FileInput *file, Program *program, Functions *funcs);
Node *Get_IN        (FileInput *file, Program *program);
Node *Get_Var       (FileInput *file, Program *program, bool init);

void SyntaxError    (FileInput *file, const char *expected);
void Simplifier     (Node *root, Node *node, HTML_Dump *dmp, LATEX_Dump *tex_dmp);
Node *solve         (Node *root, HTML_Dump *dmp, LATEX_Dump *tex_dmp);

Program     *Program_init   ();
Functions   *Function_init  ();
Lexer       *Lexer_Init     ();
Token       *Token_Init     (Equation *eq, const char *name);

Node        *Find_var       (Program *program, char *name);
void        Add_Var         (Program *program, Node *node);

void        Add_Program     (Functions *funcs, Program *program);
bool        in_funcs        (Functions *funcs, Node *node);

bool        comp            (const char *buff, const char *ref, int ref_size, int offset);
bool        is_Call         (FileInput *file, Program *program);

//---------------------------------------------------------------------------------------------------------------

bool in_funcs(Functions *funcs, Node *node) {
    
    for (int i = 0; i < funcs->free; i++) {

        if (strcmp(funcs->programs[i]->name, node->val) == 0) {

            return true;
        }
    }

    return false;
}

bool comp(FileInput *file, const char *ref) {
    printf("<%s> - <%s>\n", file->token[file->p]->name, ref);
    return strcmp(file->token[file->p]->name, ref) == 0 ? 1 : 0;
}

bool is_Call(FileInput *file, Program *program) {

    
    bool is_call_func = false;

    char *word = (char *) calloc(max_str_len, sizeof(char));

    sscanf(file->token[file->p]->name, "%s", word);
    printf("\n<%s> -- word\n", word);

    Node *word_node = NULL;

    if (word != NULL) word_node = Find_var(program, word);

    if (word_node != NULL && word_node->eq->type == FUNCTION) is_call_func = true;
     

    return is_call_func;

}

Lexer *Lexer_Init() {

    Lexer *lexer = (Lexer *) calloc(1, sizeof(Lexer));

    lexer->arr_size = 64;
    lexer->arr = (Token **) calloc(lexer->arr_size, sizeof(Token *));
    lexer->free = 0;

    return lexer;
}

Token *Token_Init(Equation *eq, const char *name) {
    Token *ans = (Token *) calloc(1, sizeof(Token));

    ans->eq = eq;
    ans->name = name;

    return ans;
}

Program *Program_init() {
    Program *ans = (Program *) calloc(1, sizeof(Program));

    // Variable *arr = (Variable *) calloc(max_var_num, sizeof(Variable));
    Node **arr = (Node **) calloc(max_var_num, sizeof(Node *));
    
    ans->name = (char *) calloc(max_str_len, sizeof(char));
    ans->var_num =   max_var_num;
    ans->variables = arr;
    ans->free =      0;

    return ans;
}

Functions *Function_init () {
    Functions *ans = (Functions *) calloc(1, sizeof(Functions));

    // Variable *arr = (Variable *) calloc(max_var_num, sizeof(Variable));
    Program **arr = (Program **) calloc(2, sizeof(Program *));

    ans->program_num =   2;
    ans->programs =      arr;
    ans->free =          0;

    return ans;
}

void Program_Dump(Program *program) {
    printf(BOLD_GREEN "\n==========================================================================\n\n" WHITE);

    printf(BLUE "pointer:        \t%p\n"
                "var_num:        \t%d\n"
                "free:           \t%d\n"
                "argument num:   \t%d\n"
                "name:           \t%s\n" WHITE, program, program->var_num, program->free, program->argument_num, program->name);

    for (int i = 0; i < program->free; i++) {
        Node_dump(program->variables[i], 0, i);
    }
    printf(BOLD_GREEN "\n\n==========================================================================\n\n\n" WHITE);

}

void Function_Dump(Functions *funcs) {

    for (int i = 0; i < funcs->free; i++) {
        Program_Dump(funcs->programs[i]);
    }
    printf("%d - amount of functions\n", funcs->free);
}

void Lexer_Dump(Lexer *lexer) {
    printf("=======================================================================================\n");
    printf("Lexer\n");
    for (int i = 0; i < lexer->free; i++) {
        printf("<%s> - %d\n", lexer->arr[i]->name, strlen(lexer->arr[i]->name));
    }
    printf("=======================================================================================\n");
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
        printf("%s ", file->token[i]->name);
    }


    printf(YELLOW "\nNote: expected - <%s>\n" WHITE, expected);
    printf(YELLOW "\nfile->p = %d\n\n" WHITE, file->p);


    abort();
}

void Add_Var(Program *program, Node *node) {
    if (program->free == program->var_num) {
        program->variables = (Node **) realloc(program->variables, 2 * program->var_num * sizeof(Node *));
        program->var_num *= 2;
    }

    program->variables[program->free] = node;
    program->free++;

}

void Add_Program(Functions *funcs, Program *program) {
    if (funcs->free == funcs->program_num) {
        funcs->programs = (Program **) realloc(funcs->programs, 2 * funcs->program_num * sizeof(Program *));
        funcs->program_num *= 2;
    }

    funcs->programs[funcs->free] = program;
    funcs->free++;
}

void Add_Token(Lexer *lexer, Token *token) {

    if (lexer->arr_size == lexer->free) {
        lexer->arr = (Token **) realloc(lexer->arr, 2 * lexer->arr_size * sizeof(Token *));
    }

    lexer->arr[lexer->free] = token;
    lexer->free++;
}

//-------------------------------------------------------------------------------------------------------------

Node *Get_Condition(FileInput *file, Program *program, Functions *funcs) {

    Node *left_E = Get_Sum(file, program, funcs);

    Node *comp_node = NULL;

    if (comp(file, equal_compare)) {
        Equation *eq = Eq_Init(OPERATOR, EQUAL_COMP, 0, NONE_VAR);
        comp_node = node_Init("==", eq);
        file->p++;

    } else if (comp(file, less_equal)) {
        Equation *eq = Eq_Init(OPERATOR, LESSE, 0, NONE_VAR);
        comp_node = node_Init("<=", eq);
        file->p++;

    } else if (comp(file, bigger_equal)) {
        Equation *eq = Eq_Init(OPERATOR, BIGGERE, 0, NONE_VAR);
        comp_node = node_Init(">=", eq);
        file->p++;

    } else if (comp(file, less_equal)) {
        Equation *eq = Eq_Init(OPERATOR, LESSE, 0, NONE_VAR);
        comp_node = node_Init("<=", eq);
        file->p++;

    } else if (comp(file, less)) {
        Equation *eq = Eq_Init(OPERATOR, LESS, 0, NONE_VAR);
        comp_node = node_Init("<", eq);
        file->p++;

    } else if (comp(file, bigger)) {
        Equation *eq = Eq_Init(OPERATOR, BIGGER, 0, NONE_VAR);
        comp_node = node_Init(">", eq);
        file->p++;

    } else {
        SyntaxError(file, "Compare Sign");
    }


    Node *right_E = Get_Sum(file, program, funcs);

    Add_Branch(comp_node, left_E,  LEFT);
    Add_Branch(comp_node, right_E, RIGHT);

    return comp_node;
}

Node *Get_Call(FileInput *file, Program *program, Functions *funcs) {

    Node *func = Get_Var(file, program, false);

    if (func == NULL || !in_funcs(funcs, func)) SyntaxError(file, "Function name");

    func->eq->type = VARIABLE; 
    func->eq->op_type = CALL;

    
    printf("YA PIDOR\n");
    if (!comp(file, open_brakets)) SyntaxError(file, open_brakets);
    file->p++;

    
    Equation *Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Variables_node = node_Init(arguments, Variables_eq, 0); 

    Add_Branch(func, Variables_node, LEFT);
    
    Node *Variables_prev = NULL;

    int i = 0;



    while (true) {


        if (comp(file, close_brakets)) break;



        if (i != 0 && !comp(file, separator)) SyntaxError(file, separator);
        if (i != 0 &&  comp(file, separator)) file->p++;


        

        Node *temp = Get_Sum(file, program, funcs);


        if (i == 0) {
            Add_Branch(Variables_node, temp, LEFT);
            Variables_prev = Variables_node;

        } else {
            Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Variables_node = node_Init(arguments, Variables_eq, 0); 
            

            Add_Branch(Variables_prev, Variables_node, RIGHT);
            Add_Branch(Variables_node, temp, LEFT);
            

            Variables_prev = Variables_node;
        }



        i++;
    
    }
    file->p++;

    return func;

}

Node *Get_OUT(FileInput *file, Program *program, Functions *funcs) {

    if (comp(file, out_func)) {
        file->p++;

        Equation *eq_out = Eq_Init(OPERATOR, OUT, 0, NONE_VAR);
        Node *out_node = node_Init(out_func, eq_out, 0);

        Node *var = NULL;

        if (comp(file, in_func))            var = Get_IN(file, program);
        else if (is_Call(file, program))    var = Get_Call(file, program, funcs);
        else                                var = Get_Sum(file, program, funcs);


        if (!comp(file, EOL)) SyntaxError(file, EOL);
        file->p++;

        Add_Branch(out_node, var, LEFT);

        return out_node;
    }
}

Node *Get_Var_Init(FileInput *file, Program *program, Functions *funcs) {
    if (comp(file, var_func)) {
        file->p++;


        Equation *eq_ans = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);
        Node *ans = node_Init(equal_sign, eq_ans);


        Node *var = Get_Var(file, program, true);
        if (var == NULL) SyntaxError(file, "Variable");


        if (!(comp(file, equal_sign))) SyntaxError(file, equal_sign);
        file->p++;


        Node *val = NULL;

        if (comp(file, in_func))   val = Get_IN(file, program);        
        else                       val = Get_Sum(file, program, funcs);       


        if (val == NULL) SyntaxError(file, "Equation");
        
        

        if (!(comp(file, EOL))) SyntaxError(file, EOL);
        file->p++;


        Add_Branch(ans, var, LEFT);
        Add_Branch(ans, val, RIGHT);
        
        Add_Var(program, var);

        return ans;

    }
}

Node *Get_IN(FileInput *file, Program *program) {

    if (comp(file, in_func)) {
        file->p++;
    
        Equation *eq = Eq_Init(OPERATOR, IN, 0, NONE_VAR);
        Node *node = node_Init(in_func, eq, 0);

        return node;

    }

}

Node *Get_IF(FileInput *file, Program *program, Functions *funcs) {
    if (comp(file, if_func)) {
        file->p++;

        Equation *eq_if = Eq_Init(OPERATOR, IF, 0, NONE_VAR);
        Node *node_if = node_Init(if_func, eq_if, 0);


        if (!comp(file, open_brakets)) SyntaxError(file, open_brakets);
        file->p++;


        Node *condition = Get_Condition(file, program, funcs);

        if (condition == NULL) SyntaxError(file, "Condition");

        // solve(condition, NULL, NULL);
        

        if (!comp(file, close_brakets)) SyntaxError(file, close_brakets);
        file->p++;


        if (!comp(file, open_figure)) SyntaxError(file, open_figure);
        file->p++;


        Node *true_cond = Get_Body(file, program, funcs);
        if (true_cond == NULL) SyntaxError(file, "Expression");


        if (!comp(file, close_figure)) SyntaxError(file, close_figure);
        file->p++;


        Add_Branch(node_if, condition, LEFT);
        Add_Branch(node_if, true_cond, RIGHT);

        return node_if;


    }
}

Node *Get_WHILE(FileInput *file, Program *program, Functions *funcs) {
    if (comp(file, while_func)) {
        file->p++;

        Equation *eq_while = Eq_Init(OPERATOR, WHILE, 0, NONE_VAR);
        Node *node_if = node_Init(while_func, eq_while, 0);


        if (!comp(file, open_brakets)) SyntaxError(file, open_brakets);
        file->p++;

         

        Node *condition = Get_Condition(file, program, funcs);


        if (condition == NULL) SyntaxError(file, "Condition");

        // solve(condition, NULL, NULL);
        
         

        if (!comp(file, close_brakets)) SyntaxError(file, close_brakets);
        file->p++;

          

        if (!comp(file, open_figure)) SyntaxError(file, open_figure);
        file->p++;

         

        Node *true_cond = Get_Body(file, program, funcs);
        if (true_cond == NULL) SyntaxError(file, "Expression");

         

        if (!comp(file, close_figure)) SyntaxError(file, close_figure);
        file->p++;

         

        Add_Branch(node_if, condition, LEFT);
        Add_Branch(node_if, true_cond, RIGHT);

        return node_if;


    }
}

Node *Get_Var(FileInput *file, Program *program, bool init = false) {

    Equation *eq = Eq_Init(VARIABLE, NONE_OP, 0, OTHER);
    Node *ans = node_Init("0", eq, 0);

    char *name = (char *) calloc(max_com_size, sizeof(char));
    int name_i = 0;  
    int token_i = 0;  

    bool was_var = false;


    while (comp(file, pointer_sign)) {
        file->p++;
        ans->eq->value++;
         
    }

    LINE
    while (comp(file, value_sign)) {
        file->p++;
        ans->eq->value--;
         
    }


    LINE
    if ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || sym == '_') {
        printf("!%c! -------------\n", sym);
        was_var = true;
        name[name_i] = sym;
        name_i++;
        token_i++;

        while ('A' <= sym && sym <= 'Z' || 'a' <= sym && sym <= 'z' || '0' <= sym && sym <= '9' || sym == '_') {
            printf("!%c! -------------\n", sym);    

            name[name_i] = sym;
            name_i++;
            token_i++;
        }

    }

    LINE
    ans->val = name;
    file->p++;

    if (was_var == false) return NULL;

    Node *var_orig = Find_var(program, name);

    if (var_orig == NULL && init == false) {
        printf(RED "UNKWNOWN VARIABLE: <%s>, file->p = %d\n" WHITE, name, file->p);
        abort();
    }
    


    return ans;

}

Node *Get_Pow(FileInput *file, Program *program, Functions *funcs) {

     

    Node *val1 = Get_Brackets(file, program, funcs);
    
     

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, POW, 0, NONE_VAR);
    Node *val = node_Init(pow_sign, eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (comp(file, pow_sign)) {

        was_sum = true;

        file->p++;
        
         

        Node *val2 = Get_Brackets(file, program, funcs);
        
         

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

Node *Get_Brackets(FileInput *file, Program *program, Functions *funcs) {

    
    printf(RED "\n\n\nNUMBER::: %s\n\n\n" WHITE, file->token[file->p]->name);

    if (comp(file, open_brakets)) {
        
        file->p++;

        Node *val = Get_Sum(file, program, funcs);
        
        if (!comp(file, close_brakets)) SyntaxError(file, close_brakets);
        file->p++;

        return val;

    } else if (is_Call(file, program)) {

        Node *val = Get_Call(file, program, funcs);

        return val;

    } else if ('0' <= file->token[file->p]->name[0] && file->token[file->p]->name[0] <= '9') {

        
        Node *val = Get_Number(file);
         
        return val;

    } else {      
        
        Node *val = Get_Var(file, program);
        
        return val;
    }
    
}

Node *Get_Mul(FileInput *file, Program *program, Functions *funcs) {
    
     

    Node *val1 = Get_Pow(file, program, funcs);
    
     

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, MUL, 0, NONE_VAR);
    Node *val = node_Init("0", eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    

    while (comp(file, mul_sign) || comp(file, div_sign)) {

        was_sum = true;

        const char *op = NULL;
        
        if (comp(file, mul_sign))  {file->p++; op = mul_sign;}
        else                       {file->p++; op = div_sign;}
        
         

        Node *val2 = Get_Pow(file, program, funcs);
        
         

        if (val2 == NULL) SyntaxError(file, "Expression");

        char *buff = (char *) calloc(max_com_size, sizeof(char));

        if (op == mul_sign) {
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

Node *Get_Sum(FileInput *file, Program *program, Functions *funcs) {

     

    Node *val1 = Get_Mul(file, program, funcs);

     

    bool was_sum = false;
    int i = 0;

    Equation *eq = Eq_Init(OPERATOR, ADD, 0, NONE_VAR);
    Node *val = node_Init("0", eq, 0);

    Node *prev = NULL;
    Node *ans = val;
    
     

    while (comp(file, plus_sign) || comp(file, minus_sign)) {

         

        was_sum = true;

        const char *op = NULL;

        if (comp(file, plus_sign)) {file->p++; op = plus_sign;}
        else                       {file->p++; op = minus_sign;}


         

        Node *val2 = Get_Mul(file, program, funcs);

         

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

Node *Get_change(FileInput *file, Program *program, Functions *funcs) {

    Equation *eq_ans = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);
    Node *ans = node_Init(equal_sign, eq_ans);

     


    Node *var = Get_Var(file, program, false);
    printf(RED "\n\n\nCHANGE::: %s\n\n\n" WHITE, var->val);
    if (var == NULL) SyntaxError(file, "Variable");
     

    if (!comp(file, equal_sign)) SyntaxError(file, equal_sign);
    file->p++;

     
    
    Node *val = NULL;

    if (comp(file, in_func)) val = Get_IN(file, program);
    else                     val = Get_Sum(file, program, funcs);

    if (val == NULL) SyntaxError(file, "Equation");

    // solve(val, NULL, NULL);
    
     

    if (!comp(file, EOL)) SyntaxError(file, EOL);
    file->p++;

         

    Add_Branch(ans, var, LEFT);
    Add_Branch(ans, val, RIGHT);

    return ans;

    
}

Node *Get_Func(FileInput *file, Program *program, Functions *funcs) {

    Equation *Program_eq = Eq_Init(FUNCTION, NONE_OP, 0, NONE_VAR);
    Node *Program_node = node_Init(func_conductor, Program_eq, 0);

    LINE
    if (!comp(file, func)) SyntaxError(file, func);
    file->p++;

    LINE
     

    Node *func_name = Get_Var(file, program, true);

    program->name = func_name->val;
    Program_node->val = func_name->val;

     
    LINE

    if (!comp(file, open_brakets)) SyntaxError(file, open_brakets);
    file->p++;

     
    LINE
    
    Equation *Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Variables_node = node_Init(variables, Variables_eq, 0); 

    Add_Branch(Program_node, Variables_node, LEFT);
    
    Node *Variables_prev = NULL;

    int i = 0;

     
    LINE

    Add_Var(program, Program_node);


    while (!comp(file, close_brakets)) {

        program->argument_num++;

        if (i != 0 && !comp(file, separator)) SyntaxError(file, separator);
        if (i != 0 &&  comp(file, separator)) file->p++;


         

        Node *temp = Get_Var(file, program, true);

         

        if (i == 0) {
            Add_Branch(Variables_node, temp, LEFT);
            Variables_prev = Variables_node;

        } else {
            Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Variables_node = node_Init(variables, Variables_eq, 0); 
            

            Add_Branch(Variables_prev, Variables_node, RIGHT);
            Add_Branch(Variables_node, temp, LEFT);
            

            Variables_prev = Variables_node;
        }

        if (temp != NULL) {
            Add_Var(program, temp);
            temp->eq->variable = ARGUMENT;
        }
         


        i++;
    
    }
    file->p++;

    Equation *Func_body_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Func_body_node = node_Init(body, Func_body_eq, 0); 

    

    printf("<%s> - ^^^^^^^^^^^^\n", file->token[file->p]->name);
    if (!comp(file, open_figure)) SyntaxError(file, open_figure);
    file->p++;

     

    
    
     


    Add_Branch(Func_body_node, Get_Body(file, program, funcs), LEFT);
    
    Add_Branch(Program_node, Func_body_node, RIGHT);

     


    if (!comp(file, close_figure)) SyntaxError(file, close_figure);
    file->p++;


    return Program_node;
}

Node *Get_Grammar(FileInput *file) {
    Equation *Program_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Program_node = node_Init(main_conductor, Program_eq, 0);

    Functions *funcs = Function_init();

    LINE
    
    Equation *Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Variables_node = node_Init(conductor, Variables_eq, 0); 

    Add_Branch(Program_node, Variables_node, LEFT);
    
    Node *Variables_prev = NULL;

    int i = 0;

    while (comp(file, func)) {
        Program *program = Program_init();

        for (int i = 0; i < funcs->free; i++) {
            Equation *eq_program = Eq_Init(FUNCTION, NONE_OP, 0, NONE_VAR);
            Node *node_program = node_Init(funcs->programs[i]->name, eq_program);

            Add_Var(program, node_program);
        }


        Add_Program(funcs, program);
        Node *temp = Get_Func(file, program, funcs);


        if (i == 0) {
            Add_Branch(Variables_node, temp, LEFT);
            Variables_prev = Variables_node;

        } else {
            Variables_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Variables_node = node_Init(conductor, Variables_eq, 0); 
            
            Add_Branch(Variables_prev, Variables_node, RIGHT);
            Add_Branch(Variables_node, temp, LEFT);
            

            Variables_prev = Variables_node;
        }

         
        LINE


        i++;
    
    }

    LINE


    if (!comp(file, stop_sign)) {
        SyntaxError(file, stop_sign);
    }
    
    Function_Dump(funcs);

    file->p++;

    LINE

    return Program_node;
}

Node *Get_Return(FileInput *file, Program *program, Functions *funcs) {
    if (comp(file, ret)) {
        file->p++;

         
    
        Equation *eq = Eq_Init(OPERATOR, RETURN, 0, NONE_VAR);
        Node *ans = node_Init(ret, eq);

        Node *expression = Get_Sum(file, program, funcs);

         

        if (!comp(file, EOL)) SyntaxError(file, EOL);
        file->p++;

        Add_Branch(ans, expression, LEFT);

        return ans;
    }
}

Node *Get_Body(FileInput *file, Program *program, Functions *funcs) {

     
    
    Equation *Body_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
    Node *Body_node = node_Init(body, Body_eq, 0); 
    Node *Body_orig = Body_node;
    
    Node *Body_prev = NULL;

    int i = 0;


    
    

    while (!comp(file, close_figure) && !comp(file, stop_sign)) {

        Node *temp = NULL;
            
         

        if      (comp(file, if_func))      temp = Get_IF(file, program, funcs);
        else if (comp(file, out_func))     temp = Get_OUT(file, program, funcs);
        else if (comp(file, ret))          temp = Get_Return(file, program, funcs);
        else if (comp(file, var_func))     temp = Get_Var_Init(file, program, funcs);
        else if (is_Call(file, program))   temp = Get_Call(file, program, funcs);
        else if (comp(file, while_func))   temp = Get_WHILE(file, program, funcs);
        else                               temp = Get_change(file, program, funcs);

        if (temp->eq->type == FUNCTION) {
            if (!comp(file, EOL))  SyntaxError(file, EOL);
            else                   file->p++;
        } 
        
         


        if (i == 0) {
            

            Add_Branch(Body_orig, temp, LEFT);
            Body_prev = Body_orig;

        } else {
            Body_eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            Body_node = node_Init("CONDUCTOR", Body_eq, 0); 

            Add_Branch(Body_prev, Body_node, RIGHT);
            Add_Branch(Body_node, temp,      LEFT);
            

            Body_prev = Body_node;
        }

        i++;
    
    }

     

    return Body_orig;
    

}

Node *Get_Number(FileInput *file) {

    int val = 0;

    Equation *eq = Eq_Init(VALUE, NONE_OP, 0, NONE_VAR);
    Node *ans = node_Init("0", eq, 0);

    
    bool was_num = false;
    int token_i = 0;
    if (sym == '*' || sym == '&') SyntaxError(file, "number");

    while ('0' <= sym && sym <= '9') {
        was_num = true;

        val = val * 10 + sym - '0';
        token_i++;
    }


    ans->eq->value = val;

    char *buff = (char *) calloc(file->p, sizeof(char));
    sprintf(buff, "%d", val);
    ans->val = buff;

    if (was_num == false) return NULL;

    file->p++;

    return ans;

}

//--------------------------------------------------------------------------------------------------------------------------------

FileInput *FileInput_Init(Token **token) {
    FileInput *ans = (FileInput *) calloc(1, sizeof(FileInput));

    ans->p = 0;
    ans->token = token;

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


    if (strcmp(root->val, in_func) == 0) {
        fprintf(fp, in_func_reverse);

    } else if (strcmp(root->val, out_func) == 0) {
        fprintf(fp, out_func_reverse);

    } else if (strcmp(root->val, if_func) == 0) {
        fprintf(fp, if_func_reverse);

    } else if (strcmp(root->val, while_func) == 0) {
        fprintf(fp, while_func_reverse);

    } else if (strcmp(root->val, var_func) == 0) {
        fprintf(fp, var_func_reverse);

    } else if (strcmp(root->val, ret) == 0) {
        fprintf(fp, ret_reverse);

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

    } else if (strcmp(root->val, equal_compare) == 0) {
        fprintf(fp, equal_compare_reverse);

    } else if (strcmp(root->val, less_equal) == 0) {
        fprintf(fp, less_equal_reverse);

    } else if (strcmp(root->val, bigger_equal) == 0) {
        fprintf(fp, bigger_equal_reverse);

    } else if (strcmp(root->val, less) == 0) {
        fprintf(fp, less_reverse);

    } else if (strcmp(root->val, bigger) == 0) {
        fprintf(fp, bigger_reverse);

    } else if (root->eq->type == VARIABLE && root->eq->value > 0) {
        fprintf(fp, "%s%s", pointer_sign_reverse, root->val);

    } else if (root->eq->type == VARIABLE && root->eq->value < 0) {
        fprintf(fp, "%s%s", value_sign_reverse, root->val);

    } else if (root->eq->type == FUNCTION) {
        fprintf(fp, "?%s?", root->val);

    } else if (root->eq->type != OPERATOR) {
        fprintf(fp, "%s", root->val);

    } else {
        printf(RED "\n\nUNKWOWN NODE: <%s>\n\n" WHITE, root->val);
        abort();

    }



    if (root->left  != NULL) create_tree_txt(root->left,  fp);
    else                     fprintf(fp, " {nill}");

    if (root->right != NULL) create_tree_txt(root->right, fp);
    else                     fprintf(fp, " {nill}");

    
    fprintf(fp, " } ");
}

//--------------------------------------------------------------------------------------------------------------------------------

#define sym_Lexer data[index]

#define Skip_spaces_Lexer while (isspace(sym_Lexer)) {      \
                        index++;                            \
                    }

Lexer *Lexer_read(const char *data) {
    int index = 0;
    int name_index = 0;

    Lexer *lexer = Lexer_Init();

    char *name = (char *) calloc(max_com_size, sizeof(char));
    Equation *eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);

    Token *token = Token_Init(eq, name);
        


    Skip_spaces_Lexer

    while (sym_Lexer != '\0') {

        printf("%c", sym_Lexer);
        Skip_spaces_Lexer


        if (!('a' <= sym_Lexer && sym_Lexer <= 'z' || 'A' <= sym_Lexer && sym_Lexer <= 'Z' || '0' <= sym_Lexer && sym_Lexer <= '9' || sym_Lexer == '_')) {

            
            name = (char *) calloc(1, sizeof(char));
            Skip_spaces_Lexer

            name[0] = sym_Lexer;

            eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            token = Token_Init(eq, name);
            index++;

            Skip_spaces_Lexer

            Add_Token(lexer, token);

        } else {

            Skip_spaces_Lexer

            name = (char *) calloc(max_com_size, sizeof(char));
            eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);
            token = Token_Init(eq, name);
            
            Skip_spaces_Lexer


            sscanf(data + index, "%[A-Za-z0-9_]", name);
            index += strlen(name);

            Skip_spaces_Lexer

            Add_Token(lexer, token);
        }

        Skip_spaces_Lexer

        
        
        Skip_spaces_Lexer
        

    }

    Lexer_Dump(lexer);

    return lexer;
}

int main() {

    HTML_Dump *dmp = dmp_Init();

    char *data = read_file("save_file.txt");

    printf(GREEN "\nREAD\n" WHITE);

    Lexer *lexer = Lexer_read(data);

    printf(GREEN "\nLEXED\n" WHITE);

    FileInput *file = FileInput_Init(lexer->arr);

    printf(GREEN "\nREAD LEXER\n" WHITE);

    Node *ans = Get_Grammar(file);

    printf(GREEN "\nREAD GRAMMAR\n" WHITE);

    update_html(dmp, ans);
    
    FILE *fp = fopen(txt_name, "w");

    if (fp == NULL) perror(RED "\n\nUNABLE TO OPEN FILE\n\n" WHITE);

    create_tree_txt(ans, fp);

    printf(GREEN "\nDONE\n" WHITE);

    // dmp_Close(dmp);
    // latex_Close(latex_dmp, orig, ans);

}