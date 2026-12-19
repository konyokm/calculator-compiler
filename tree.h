#include <stdio.h>
#include <malloc.h>
#include <string>
#include <time.h>
#include <stdlib.h>
#include <Windows.h>

#undef OUT
#undef IN

// 10 если инпут, сравнение, определенмие, графику покрасивше.

enum EQUATION_TYPE {
    VALUE    =  0,
    VARIABLE =  1,
    OPERATOR =  2,
    CONDUCTOR = 3,
    FUNCTION  = 4,
};

enum OPERATOR_TYPE {
    NONE_OP =    0,

    ADD =        1,
    SUB =        2,
    MUL =        3,
    DIV =        4,
    LOG =        5,
    POW =        6,

    EQUAL =      7,
    OUT =        8,
    IF =         9,
    IN =         10,
    WHILE =      11,

    EQUAL_COMP = 12,
    LESSE =      13,
    BIGGERE =    14,
    LESS =       15,
    BIGGER =     16,
    
    RETURN =     17,
    CALL =       18,
};

enum VARIABLE_TYPE {
    NONE_VAR =  0,

    
    X = 1, 
    Y = 2, 
    Z = 3,

    OTHER =     -1,
    ARGUMENT =  -2,
    POINTER =   -3,
    VALUE_P =   -4,
};


struct Equation {
    EQUATION_TYPE   type;

    OPERATOR_TYPE   op_type;
    double          value;
    VARIABLE_TYPE   variable;
};

struct Token {
    Equation    *eq;
    const char  *name;
};

struct Node {
    const char  *val;
    int         depth;

    Equation *eq;

    Node *left;
    Node *right;
    Node *parent;
};

#define RED                 "\x1b[31m"
#define GREEN               "\e[0;32m"
#define BLUE                "\e[0;34m"
#define WHITE               "\e[0;37m"
#define YELLOW              "\e[0;33m"
#define PURPLE              "\e[0;35m"
#define BOLD_RED            "\e[1;31m"
#define BOLD_GREEN          "\e[1;32m"
#define UNDERLINED_BLUE     "\e[4;34m"
#define UNDERLINED_RED      "\e[4;31m"

#include "node_stack.h"

//----------------------------------------------------------------------------------------------------------

// #define HTML
// #define SLOWDEBUG
// #define ONDEBUG_PRINT
// #define ONDEBUG

//----------------------------------------------------------------------------------------------------------

#ifdef ONDEBUG_PRINT
    #define DEBPRINTF()  printf("FILE: %s\nLINE: %d\n\n", __FILE__, __LINE__)
#else 
    #define DEBPRINTF() ;
#endif

#ifdef ONDEBUG
    #define VERIFY_TREE(...)  verify_tree(__VA_ARGS__)
#else 
    #define VERIFY_TREE(...) ;
#endif

#ifdef HTML
    #define UPDATE_HTML(...) update_html(__VA_ARGS__)
#else 
    #define UPDATE_HTML(...) ;
#endif

//----------------------------------------------------------------------------------------------------------

const       size_t min_tree_size =      8;
const       size_t resize_coef =        2;
char        def_value[]      =          "Some text here :)";
const int   dump_sep =                  60;
const int   max_str_len =               50;

//----------------------------------------------------------------------------------------------------------

const char *in_func_reverse =       "in";                
const char *out_func_reverse =      "out";                               
const char *if_func_reverse =       "if";     
const char *while_func_reverse =    "while";                    
const char *var_func_reverse =      "var";                                  
const char *change_func_reverse =   "change";                            
const char *ret_reverse =           "ret";  
                                  
const char *conductor =             "CONDUCTOR";                                   
const char *body =                  "BODY";                                       
const char *func_conductor =        "FUNC";                                 
const char *main_conductor =        "MAIN";                                    
const char *variables =             "VARIABLES";                                  
const char *arguments =             "ARGUMENTS";                                

const char *equal_sign_reverse =    "=";                              
const char *open_brakets_reverse =  "(";                                    
const char *close_brakets_reverse = ")";                                 
const char *open_figure_reverse  =  "{";                      
const char *close_figure_reverse  = "}";                      
const char *EOL_reverse =           ";";                                      
const char *stop_sign_reverse =     "$";                                  
const char *pointer_sign_reverse =  "&";                                  
const char *value_sign_reverse =    "*"; 

const char *plus_sign_reverse =     "+";  
const char *minus_sign_reverse =    "-";            
const char *mul_sign_reverse =      "*";           
const char *div_sign_reverse  =     "/";           
const char *pow_sign_reverse  =     "^";  

const char *equal_compare_reverse = "==";  
const char *less_equal_reverse =    ">=";  
const char *bigger_equal_reverse =  "<=";  
const char *less_reverse  =         "<";   
const char *bigger_reverse  =       ">";   

//----------------------------------------------------------------------------------------------------------

enum ERRORS {
    CORRECT     = 0,
    PARENT_SON  = 1,
    SIZE_ERROR  = 2,
    FREE_I_ERROR= 3,
};

enum CHAR_TO_DOUBLE {
    STRING = 0,
    OPEN =   1,
    CLOSE =  2,

};

enum LEFTRIGHT {
    NOTST = 0,
    LEFT =  1,
    RIGHT = 2,
};

enum POINTER {
    BEGIN_TREE =    0,
    END_TREE =      -1,
};

//-----------------------------------------------------------------------------------------------------------


struct HTML_Dump {
    FILE *file;
    char *file_name;
};

struct LATEX_Dump {
    FILE *fp;
    const char *name;
};

//----------------------------------------------------------------------------------------------------------

ERRORS verify_tree(Node *root);

//----------------------------------------------------------------------------------------------------------

Equation *Eq_Init(EQUATION_TYPE type, OPERATOR_TYPE op_type, double value, VARIABLE_TYPE variable);

//----------------------------------------------------------------------------------------------------------

void        node_Destroy   (Node *node);
void        dmp_Close      (HTML_Dump *dmp);

//----------------------------------------------------------------------------------------------------------

void        Node_dump      (Node *node, int line, int i);
void        update_html    (HTML_Dump *dmp, Node *root, int line, const char *func, Node *focus);
Node        *read_tree     (FILE *fp);
void        print_branch   (Node *node, char mode);
char        *visual_Dump   (Node *root, Node *focus);

//----------------------------------------------------------------------------------------------------------

void        write_tree     (FILE *fp, Node *node);
size_t      return_id      (Node *node);
void        skip_space     (FILE *fp);
void        Add_Branch     (Node *parent, Node *node, LEFTRIGHT left_or_right, HTML_Dump *dmp);

//----------------------------------------------------------------------------------------------------------

HTML_Dump   *dmp_Init      ();
Node        *node_Init     (const char *val, Equation *eq, int depth);
Node        *copy_tree     (Node *root, HTML_Dump *dmp);

//----------------------------------------------------------------------------------------------------------------

ERRORS verify_tree(Node *root) {

    //TODO: make norm verifiyer

    return CORRECT;
}

//----------------------------------------------------------------------------------------------------------------

Equation *Eq_Init(EQUATION_TYPE type, OPERATOR_TYPE op_type, double value, VARIABLE_TYPE variable) {
    Equation *eq = (Equation *) calloc(1, sizeof(Equation));

    eq->op_type   = op_type;
    eq->value     = value;
    eq->variable  = variable;
    eq->type      = type;

    return eq;
}

//---------------------------------------------------------------------------------------------------------------

void write_to_file(FILE *dump_file, Node *node, Node *focus) {

    if (node == focus) {

        DEBPRINTF();

        fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%lg}|{variable|%d}}\", fillcolor=green];\n", 
            return_id(node),          return_id(node), node->val, 
            return_id(node->parent),  return_id(node->left), 
            return_id(node->right),  node->eq->type, node->eq->op_type, node->eq->value,
            node->eq->variable);

        DEBPRINTF();

    } else if (node->left == NULL && node->right == NULL) {

        DEBPRINTF();

        fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%lg}|{variable|%d}}\", fillcolor=yellow];\n", 
            return_id(node),          return_id(node), node->val, 
            return_id(node->parent),  return_id(node->left), 
            return_id(node->right),  node->eq->type, node->eq->op_type, node->eq->value,
            node->eq->variable);

        DEBPRINTF();

    } else {

        fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%lg}|{variable|%d}}\"];\n", 
                return_id(node),          return_id(node), node->val, 
                return_id(node->parent),  return_id(node->left), 
                return_id(node->right),  node->eq->type, node->eq->op_type, node->eq->value,
                node->eq->variable);

        DEBPRINTF();
    }


    
    if (node->left != NULL)  fprintf(dump_file, "elem_%zu -> elem_%zu;\n", return_id(node), return_id(node->left));
    if (node->right != NULL) fprintf(dump_file, "elem_%zu -> elem_%zu;\n", return_id(node), return_id(node->right));

    if (node->left != NULL)  write_to_file(dump_file, node->left,  focus);
    if (node->right != NULL) write_to_file(dump_file, node->right, focus);

}

size_t return_id(Node *node) {
    return (size_t) node % 100000;
}

char *visual_Dump(Node *root, Node* focus = NULL) {
    time_t now = time(NULL);
    tm *date =localtime(&now);

    // if (localtime_s(&date, &now) != 0) {
    //     fprintf(stderr, "localtime_s failed\n");
    // }


    char name_dump[100] = {};

    DEBPRINTF();

    sprintf(name_dump, "dumps\\Tree_dump_%d_%d_%d__%d_%d_%d", date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);

    DEBPRINTF();

    char cmd_mkdir[100] = {};
    sprintf(cmd_mkdir, "mkdir %s", name_dump);  

    DEBPRINTF();

    // printf(RED "%s" WHITE, cmd_mkdir);
    system(cmd_mkdir);

    DEBPRINTF();

    char file_name_dot[100] = {};
    sprintf(file_name_dot, "%s\\Tree_dump_%d_%d_%d__%d_%d_%d.dot", name_dump, date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);
    
    FILE *dump_file = fopen(file_name_dot, "w");

    DEBPRINTF();

    #ifdef ONDEBUG
    if (dump_file == NULL) perror(UNDERLINED_RED "FILE NOT OPENED" WHITE);
    #endif

    fprintf(dump_file, "digraph Tree_dump {\n\n");
    fprintf(dump_file, "// Tree dump from visual_Dump()\n\n");
    
    fprintf(dump_file, "node [shape=record, style=\"filled,rounded\", fillcolor=white];\n\n");
    fprintf(dump_file, "edge [color=blue];\n\n");
    
    fprintf(dump_file, "// Nodes\n\n");
    
    DEBPRINTF();

    // for (size_t i = 0; i < tree->free; i++) {
    //     if (tree->nodes[i] == focus) {
    //         DEBPRINTF();
    //         fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%d}|{variable|%d}}\", fillcolor=green];\n", 
    //             return_id(tree->nodes[i]),          return_id(tree->nodes[i]), tree->nodes[i]->val, 
    //             return_id(tree->nodes[i]->parent),  return_id(tree->nodes[i]->left), 
    //             return_id(tree->nodes[i]->right),  tree->nodes[i]->eq->type, tree->nodes[i]->eq->op_type, tree->nodes[i]->eq->value,
    //             tree->nodes[i]->eq->variable);
    //         DEBPRINTF();
    //         continue;

    //     } else if (tree->nodes[i]->left == NULL && tree->nodes[i]->right == NULL) {
    //         DEBPRINTF();
    //         fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%d}|{variable|%d}}\", fillcolor=yellow];\n", 
    //             return_id(tree->nodes[i]),          return_id(tree->nodes[i]), tree->nodes[i]->val, 
    //             return_id(tree->nodes[i]->parent),  return_id(tree->nodes[i]->left), 
    //             return_id(tree->nodes[i]->right),  tree->nodes[i]->eq->type, tree->nodes[i]->eq->op_type, tree->nodes[i]->eq->value,
    //             tree->nodes[i]->eq->variable);
    //         DEBPRINTF();
    //         continue;
    //     }

    //     fprintf(dump_file, "elem_%zu [label=\"{{id|%zu}|{val|%s}|{parent|%zu}|{left|%zu}|{right|%zu}|{type|%d}|{opeation|%d}|{value|%d}|{variable|%d}}\"];\n", 
    //             return_id(tree->nodes[i]),          return_id(tree->nodes[i]), tree->nodes[i]->val, 
    //             return_id(tree->nodes[i]->parent),  return_id(tree->nodes[i]->left), 
    //             return_id(tree->nodes[i]->right),  tree->nodes[i]->eq->type, tree->nodes[i]->eq->op_type, tree->nodes[i]->eq->value,
    //             tree->nodes[i]->eq->variable);
    //     DEBPRINTF();
    // 

    write_to_file(dump_file, root, focus);
    
    DEBPRINTF();

    fprintf(dump_file, "// Edges\n\n");

    
    
    DEBPRINTF();


    fprintf(dump_file, "}");

    fclose(dump_file);



    //-----------------------     creating png     ----------------------------------------------------------

    char file_name_svg[100] = {};
    sprintf(file_name_svg, "Tree_dump_%d_%d_%d__%d_%d_%d.png", date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);



    char cmd_command[200] = {};
    sprintf(cmd_command, "dot -Tpng %s -o %s\\%s", file_name_dot, name_dump, file_name_svg);
    // printf("\n%s\n", cmd_command);

    // system("echo test");
    int ret_code = system(cmd_command);

    if (ret_code == -1) printf("System failed");

    // #ifdef ONDEBUG
    // if (ret_code != -1) printf(BOLD_GREEN "\nDUMPED WITH SUCCESS\n" WHITE);
    // #endif

    char *ret_val = (char *) calloc(100, sizeof(char));
    sprintf(ret_val, "Tree_dump_%d_%d_%d__%d_%d_%d", date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);

    Sleep(1000);

    return ret_val;
}

void dmp_Close(HTML_Dump *dmp) {


    // char *html_file = (char *) calloc(100, sizeof(char));
    // sprintf(html_file, "dumps\\%s.html", dmp->file_name);
    // FILE *fp_html = fopen(dmp->file_name, "a");

    #ifdef ONDEBUG 
    if (dmp->file == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(dmp->file, "</body>\n");
    fprintf(dmp->file, "</html>\n");

    fclose(dmp->file);
    free(dmp);
}

HTML_Dump *dmp_Init() {
    time_t now = time(NULL);
    tm *date =localtime(&now);

    char filename[100] = {};
    sprintf(filename, "Tree_dump_%d_%d_%d__%d_%d_%d", date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);

    HTML_Dump *dmp = (HTML_Dump *) calloc(1, sizeof(HTML_Dump));

    char *html_file = (char *) calloc(100, sizeof(char));
    sprintf(html_file, "dumps\\%s.html", filename);
    FILE *fp_html = fopen(html_file, "w");

    #ifdef ONDEBUG 
    if (fp_html == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(fp_html, "<!DOCTYPE html>\n");
    fprintf(fp_html, "<html lang=\"en\">\n");

    fprintf(fp_html, "<head>\n");
    fprintf(fp_html, "<meta charset=\"UTF-8\">\n");
    fprintf(fp_html, "<title>Tree dump</title>\n");
    fprintf(fp_html, "</head>\n");

    fprintf(fp_html, "<body>\n");

    fprintf(fp_html, "<header>\n");
    fprintf(fp_html, "<h1>Tree Dump</h1>\n");



    dmp->file =      fp_html;
    dmp->file_name = html_file;
    // printf("%s", dmp->file_name);

    fclose(fp_html);

    return dmp;

}

void update_html(HTML_Dump *dmp, Node *root, int line = -1, const char *func = "DEFAULT", Node *focus = NULL) {
if (dmp != NULL){
    FILE *fp_html = fopen(dmp->file_name, "a");

    DEBPRINTF();

    if (root == NULL) {
        printf(RED "\n\nZERO ROOT POINTER\n\n" WHITE);
    }


    char *dump_name = visual_Dump(root, focus);
    DEBPRINTF();

    #ifdef ONDEBUG 
    if (fp_html == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(fp_html, "\n<div style=\"margin: 20px; display: flex; font-size: 30px;\">\n");
    fprintf(fp_html, "<p>Func: %s <br>LINE: %d</p>\n", 
            func, line);

    fprintf(fp_html, "<img src=\"%s\\%s.png\" alt=\"Dump\" style=\"float: right; margin-left: 15px; margin-bottom: 10px;\">\n"
                       "<br>", dump_name, dump_name);
    fprintf(fp_html, "</div>\n\n");

    fclose(fp_html);

    #ifdef SLOWDEBUG
    getchar();
    #endif
}
}

//----------------------------------------------------------------------------------------------------------------

void write_to_latex(FILE *dump_file, Node *node) {

    if (node->right != NULL && node->left != NULL) fprintf(dump_file, "(");

    if (strcmp(node->val, "log") == 0) {
        fprintf(dump_file, "\\log_{");

    } else if (strcmp(node->val, "/") == 0) {
        fprintf(dump_file, "\\frac{");

    } else if (strcmp(node->val, "^") == 0) {
        fprintf(dump_file, "{");

    }

    if (node->left != NULL) write_to_latex(dump_file, node->left);

    if (strcmp(node->val, "*") == 0) {
        fprintf(dump_file, " \\cdot ", node->val);

    } else if (strcmp(node->val, "log") == 0) {
        fprintf(dump_file, "} ");

    } else if (strcmp(node->val, "/") == 0) {
        fprintf(dump_file, "}{");

    } else if (strcmp(node->val, "^") == 0) {
        fprintf(dump_file, "}^{");

    } else if (strcmp(node->val, "2.71828") == 0) {
        fprintf(dump_file, "e");

    } else if (node->eq->type == VARIABLE) {
        fprintf(dump_file, "\\text{%s}", node->val);

    } else {
        fprintf(dump_file, " %s ", node->val);
    }

    if (node->right != NULL) write_to_latex(dump_file, node->right);

    if (strcmp(node->val, "/") == 0) {
        fprintf(dump_file, "}");

    } else if (strcmp(node->val, "^") == 0) {
        fprintf(dump_file, "}");

    }

    if (node->right != NULL && node->left != NULL) fprintf(dump_file, ")");

}

LATEX_Dump *latex_dump_init(Node *root) {

    time_t now = time(NULL);
    tm *date =localtime(&now);

    char filename[100] = {};
    sprintf(filename, "Tree_dump_%d_%d_%d__%d_%d_%d", date->tm_year + 1900,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min, date->tm_sec);

    LATEX_Dump *dmp = (LATEX_Dump *) calloc(1, sizeof(HTML_Dump));

    char *html_file = (char *) calloc(100, sizeof(char));
    sprintf(html_file, "dumps\\%s.tex", filename);
    FILE *fp_html = fopen(html_file, "w");

    #ifdef ONDEBUG 
    if (fp_html == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(fp_html, "\\documentclass[a4paper,12pt]{article} \n");
    fprintf(fp_html, "\\usepackage{amsmath,amsfonts,amssymb,amsthm,mathtools}\n");
    fprintf(fp_html, "\\usepackage[english,russian]{babel}\n");

    fprintf(fp_html, "\\author{Коновалов Максим (Он же -- mAk\\$kun1)}\n");
    fprintf(fp_html, "\\title{Чёртово дифференцирование чёртовых математических выражений}\n");
    fprintf(fp_html, "\\date{}\n");
    fprintf(fp_html, "\\begin{document}\n");

    fprintf(fp_html, "\\maketitle\n");

    fprintf(fp_html, "\\newpage\n");
    fprintf(fp_html, "\\section*{Изначальное выражение}\n");

    
    fprintf(fp_html, "\\begin{equation}\n");
    write_to_latex(fp_html, root);
    fprintf(fp_html, "\n\\end{equation}\n");
    
    fprintf(fp_html, "\n\\section*{Взятие производной выражение}\n");

    dmp->fp =   fp_html;
    dmp->name = html_file;
    // printf("%s", dmp->file_name);

    fclose(fp_html);

    return dmp;

}

void update_latex(LATEX_Dump *dmp, Node *root, int line = -1, const char *func = "DEFAULT", Node *focus = NULL) {
if (dmp != NULL) {
    FILE *fp_html = fopen(dmp->name, "a");

    // DEBPRINTF();
    // char *dump_name = visual_Dump(root, focus);
    // DEBPRINTF();

    #ifdef ONDEBUG 
    if (fp_html == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(fp_html, "\\subsection*{part of differentiation}\n");
    fprintf(fp_html, "In function: %s, line = %d\n", func, line);
    fprintf(fp_html, "\\begin{equation}\n");

    write_to_latex(fp_html, root);

    fprintf(fp_html, "\n\\end{equation}\n\n");

    fclose(fp_html);
}
}

void latex_Close(LATEX_Dump *dmp, Node *orig, Node *root) {

    FILE *dump_file = fopen(dmp->name, "a");

    #ifdef ONDEBUG 
    if (dmp->fp == NULL) printf(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    #endif

    fprintf(dump_file, "\\section*{Ответ}\n");
    
    fprintf(dump_file, "Итоговый ответ:\n");
    
    fprintf(dump_file, "\\begin{equation}\n");
    fprintf(dump_file, "\n");
    write_to_latex(dump_file, root);
    fprintf(dump_file, "\n");
    fprintf(dump_file, "\\end{equation}\n\n");
    fprintf(dump_file, "\\end{document}\n");

    fclose(dump_file);
    free(dmp);
}
//----------------------------------------------------------------------------------------------------------------

Node *copy_tree(Node *root, HTML_Dump *dmp) {


    if (root->left == NULL && root->right == NULL) {

        char *val = (char *) calloc(20, sizeof(char));
        strcpy(val, root->val);

        Equation *eq = Eq_Init(root->eq->type, root->eq->op_type, root->eq->value, root->eq->variable);
        Node *node_new = node_Init(val, eq, 0);

        Add_Branch(NULL, node_new, NOTST, dmp);


        return node_new;

    } else {


        Node *right = root->right;
        Node *left  = root->left;
        

        char *val = (char *) calloc(20, sizeof(char));
        strcpy(val, root->val);

        Equation *eq = Eq_Init(root->eq->type, root->eq->op_type, root->eq->value, root->eq->variable);
        Node *node_ans = node_Init(val, eq, 0);

        
        if (root->parent == NULL) Add_Branch(NULL, node_ans, NOTST, dmp);
        Add_Branch(node_ans, copy_tree(left, dmp),  LEFT,  dmp);
        Add_Branch(node_ans, copy_tree(right, dmp), RIGHT, dmp);        

        return node_ans;
    }
}

void Add_Branch(Node *parent, Node *node, LEFTRIGHT left_or_right = NOTST, HTML_Dump *dmp = NULL) {
    VERIFY_TREE(tree);


    if (node != NULL) {

        if (left_or_right == LEFT) {
            parent->left =  node;

        } else if (left_or_right == RIGHT) {
            parent->right = node;

        } else if (parent != NULL) {
            printf(RED "ERROR: UNKNOWN BRANCH: %d" WHITE, left_or_right);
        }

        node->parent = parent;

        VERIFY_TREE(tree);

    }

}

void node_Destroy(Node *node) {
    node->depth =   0;
    node->left =    0;
    node->parent =  0;
    node->right =   0;
    node->val =     0;
    
    free(node->eq);
}

void Node_dump(Node *node, int line = -1, int i = 0) {

    printf( "Node №%d, pointer = %p \n"
            "Parent = %p \n"
            "left = %p    right = %p \n"
            "Value: <%s> \n"
            "Type: <%d>\n"
            "OPERATOR: <%d>\n"
            "VALUE: <%lg>\n"
            "VARIABLE: <%d>\n"
            "Depth: %d \n"
            "LINE: %d \n\n",
            i, node,
            node->parent,
            node->left, node->right,
            node->val, node->eq->type, node->eq->op_type, 
            node->eq->value, node->eq->variable, node->depth, line);  
    
}

Node *read_tree(FILE *fp) {

    #ifdef ONDEBUG
    if (fp == NULL) {
        perror(UNDERLINED_RED "UNABLE TO READ FILE" WHITE);
    }
    #endif

    DEBPRINTF();

    int count =     0;
    int cur_depth = -1;
    bool mid = false;
    Node_Stack *node_stk = Node_Stack_Init();

    while (true) {
        mid = false;
        skip_space(fp);

        int c = 0;
        if ((c = getc(fp)) == EOF) {
            break;
        }


        if (c == '{') {

            
            cur_depth++;

            skip_space(fp);
            char ch = fgetc(fp);

            // printf(GREEN "%c -- ch \n\n" WHITE, ch);

            char *str = (char *) calloc(max_str_len, sizeof(char));

            #ifdef ONDEBUG
            if (str == NULL) {
                perror(UNDERLINED_RED "UNABLE TO CALLOC STRING" WHITE);
            }
            #endif

            if (ch == '<') {

                fscanf(fp, "%[^>]50", str);

                // printf("\n\n|%s|\n\n", str);



                Equation *eq = NULL;
                if (strcmp(str, plus_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, ADD, 0, NONE_VAR);

                } else if (strcmp(str, minus_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, SUB, 0, NONE_VAR);

                } else if (strcmp(str, mul_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, MUL, 0, NONE_VAR);

                } else if (strcmp(str, div_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, DIV, 0, NONE_VAR);

                } else if (strcmp(str, pow_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, POW, 0, NONE_VAR);

                } else if (strcmp(str, in_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, IN, 0, NONE_VAR);

                } else if (strcmp(str, out_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, OUT, 0, NONE_VAR);

                } else if (strcmp(str, if_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, IF, 0, NONE_VAR);

                } else if (strcmp(str, while_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, WHILE, 0, NONE_VAR);

                } else if (strcmp(str, var_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);

                } else if (strcmp(str, change_func_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);

                } else if (strcmp(str, equal_sign_reverse) == 0) {
                    eq = Eq_Init(OPERATOR, EQUAL, 0, NONE_VAR);

                } else if (strcmp(str, "CONDUCTOR") == 0) {
                    eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);

                } else if (strcmp(str, "VAR") == 0) {
                    eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);

                } else if (strcmp(str, equal_sign_reverse) == 0) {
                    eq = Eq_Init(CONDUCTOR, NONE_OP, 0, NONE_VAR);

                } else {
                    eq = Eq_Init(VALUE, NONE_OP, atof(str), NONE_VAR);

                }

                

                Node *node = node_Init(str, eq, cur_depth);

                // Node_dump(node, __LINE__, 4);

                Push_node(node_stk, node);

                count++;
        
            } else {
                ungetc(ch, fp);
            }

            // Node_Stack_Dump(node_stk);

        } else if (c == '}') {
            cur_depth--;
            
            skip_space(fp);

            char ch = fgetc(fp);

            if (ch == '<') {
                mid = true;

            } else {
                mid = false;
            }


            ungetc(ch, fp);

            if (!mid) {

                Node *right  = Pop_node(node_stk);
                Node *center = Pop_node(node_stk);
                Node *left   = Pop_node(node_stk);
                
                Add_Branch(center, right, RIGHT, NULL);
                Add_Branch(center, left,  LEFT,  NULL);

                // Node_dump(center, __LINE__, 1);
                Push_node(node_stk, center);

            } else {

                skip_space(fp);
                fgetc(fp);
                char *str = (char *) calloc(max_str_len, sizeof(char));

                fscanf(fp, "%[^>]50", str);

                Equation *eq = NULL;
                if (strcmp(str, "+") == 0) {
                    eq = Eq_Init(OPERATOR, ADD, 0, NONE_VAR);

                } else if (strcmp(str, "-") == 0) {
                    eq = Eq_Init(OPERATOR, SUB, 0, NONE_VAR);

                } else if (strcmp(str, "*") == 0) {
                    eq = Eq_Init(OPERATOR, MUL, 0, NONE_VAR);

                } else if (strcmp(str, "/") == 0) {
                    eq = Eq_Init(OPERATOR, DIV, 0, NONE_VAR);

                } else if (strcmp(str, "^") == 0) {
                    eq = Eq_Init(OPERATOR, POW, 0, NONE_VAR);

                } else if (strcmp(str, "log") == 0) {
                    eq = Eq_Init(OPERATOR, LOG, 0, NONE_VAR);

                } else if (strcmp(str, "x") == 0) {
                    eq = Eq_Init(VARIABLE, NONE_OP, 0, X);

                } else if (strcmp(str, "y") == 0) {
                    eq = Eq_Init(VARIABLE, NONE_OP, 0, Y);

                } else if (strcmp(str, "e") == 0) {
                    eq = Eq_Init(VALUE, NONE_OP, 2.71828, NONE_VAR);

                } else {
                    char *end;
                    eq = Eq_Init(VALUE, NONE_OP, atof(str), NONE_VAR);
                }

                if (eq == NULL) {
                    printf(BOLD_RED "\n\n\nUNKWNONW EQUATION: <%s>\n\n\n" WHITE, str);
                    return NULL;
                }

                Node *node = node_Init(str, eq, cur_depth);

                // Node_dump(node, __LINE__, 3);

                Push_node(node_stk, node);

                count++;
            }
            
            // printf("\n\n%c -- %d\n\n", ch, mid);

            // Node_Stack_Dump(node_stk);
        }
        
    }
    DEBPRINTF();

    Node *root = Pop_node(node_stk);

    Add_Branch(NULL, root, NOTST, NULL);

    return root;
}

void write_tree(FILE *fp, Node *node) {
    fprintf(fp, " { ");

    fprintf(fp, " <%s> ", node->val);

    if (node->left != NULL) write_tree(fp, node->left);

    if (node->right != NULL) write_tree(fp, node->right);

    fprintf(fp, " } ");
}

void skip_space(FILE *fp) {

    #ifdef ONDEBUG
    if (fp == NULL) {
        perror(UNDERLINED_RED "UNABLE TO OPEN FILE" WHITE);
    }
    #endif

    int c = 0;

    while (isspace(c = getc(fp))) {
        continue;
    }

    ungetc(c, fp);
}

void print_branch(Node *node, char mode = 'i') {


    printf(RED " { " WHITE);

    if (mode == 'p') printf(GREEN " <%s> " WHITE, node->val);

    if (node->left != NULL) print_branch(node->left, mode);

    if (mode == 'i') printf(GREEN " <%s> " WHITE, node->val);

    if (node->right != NULL) print_branch(node->right, mode);

    if (mode == 'b') printf(GREEN " <%s> " WHITE, node->val);

    printf(RED " } " WHITE);
}

/*
void tree_Dump(Node *root, int line = -1) {
    printf("\n\n");
    for (int i = 0; i < dump_sep; i++) {
        printf(GREEN "=");
    }

    printf(WHITE "\n\nTree dump: \n");
    printf(WHITE "Line: %d \n", line);
    printf(GREEN "Free: %zu \n\n" WHITE, tree->free);

    // printf("Preorder: \n");
    // print_branch(*tree->nodes, 'p');

    // printf("\n\nInorder: \n");
    // print_branch(*tree->nodes, 'i');

    // printf("\n\nBackorder: \n");
    // print_branch(*tree->nodes, 'b');

    printf("\n\n");

    for (size_t i = 0; i < tree->free; i++) {
        
        printf( "Node %zu, pointer = %p \n"
                "Parent = %p \n"
                "left = %p    right = %p \n"
                "Value: <%s> \n"
                "cur_depth = %d \n\n",
                i, tree->nodes[i],
                tree->nodes[i]->parent,
                tree->nodes[i]->left, tree->nodes[i]->right,
                tree->nodes[i]->val, tree->nodes[i]->depth);
    }


    printf("\n\n");
    for (int i = 0; i < dump_sep; i++) {
        printf(GREEN "=");
    }
    printf(WHITE "\n\n");
}
*/

bool tree_Comp(Node* root1, Node *root2) {
    if (root1->left == NULL && root2->left == NULL && root1->right == NULL && root2->right == NULL) {

        if (root1->eq->op_type == root2->eq->op_type && root1->eq->type     == root2->eq->type && 
            root1->eq->value   == root2->eq->value   && root1->eq->variable == root2->eq->variable) {
            return true;

        } else {
            return false;
        }

    } else {

        if (root1->left != NULL && root2->left != NULL && root1->right != NULL && root2->right != NULL) {
            return tree_Comp(root1->left, root2->left) && tree_Comp(root1->right, root2->right);

        } else {
            return false;
        }
    }
}

Node *node_Init(const char *val = def_value, Equation *eq = NULL, int depth = 0) {
    // Node ans = {.val = val, .depth = depth, .left = NULL, .right = NULL, .parent = NULL};
    Node *ans = (Node *) calloc(1, sizeof(Node));

    #ifdef ONDEBUG
    if (ans == NULL) {
        perror(UNDERLINED_RED "UNABLE TO CALLOC NODE" WHITE);
    }
    #endif
    
    ans->val =      val;
    ans->depth =    depth;

    if (eq != NULL) ans->eq = eq;

    return ans;
}




// int main() {

//     FILE *read_file = fopen("read.txt", "r");

//     Tree *tree = read_tree(read_file);

//     tree_Dump(tree, __LINE__);

//     visual_Dump(tree);

// }

