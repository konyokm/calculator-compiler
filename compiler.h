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

const char *equal_compare = "==";           // ==
const char *less_equal =    ">=";           // >=
const char *bigger_equal =  "<=";           // <=
const char *less  =         "<";            // <
const char *bigger  =       ">";            // >


         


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