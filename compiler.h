#include "tree.h"





const int min_size   =      256;
const int max_com_size =    64;
const int max_var_num =     10;
const char txt_name[] =     "backend_output.txt";

const char *in_func =       "ddtcnb";       // in
const char *out_func =      "dsdjl";        // out
const char *if_func =       "tckb";         // if
const char *while_func =    "gjrf";         // while
const char *var_func =      "gthtvtyyfz";   // var
const char *change_func =   "smack that";   // change
const char *func =          "aeyrwbz";      // def
const char *ret =           "dthyenm";      // return

const char *equal_sign =    "=";            // =
const char *separator =     ",";            // ,
const char *open_brakets =  "(";            // (
const char *close_brakets = ")";            // )
const char *open_figure  =  "{";            // {
const char *close_figure  = "}";            // }
const char *EOL =           ";";            // ;
const char *stop_sign =     "$";            // $
const char *pointer_sign =  "&";            // &
const char *value_sign =    "*";            // *

const char *plus_sign =     "+";            // +
const char *minus_sign =    "-";            // -
const char *mul_sign =      "*";            // *
const char *div_sign  =     "/";            // /
const char *pow_sign  =     "^";            // ^

const char *equal_compare = "==";           // ==
const char *less_equal =    ">=";           // >=
const char *bigger_equal =  "<=";           // <=
const char *less  =         "<";            // <
const char *bigger  =       ">";            // >


struct LexyGraph {
    Node        **nodes;

    int         nodes_num;
    int         free;
};


struct Variable {
    Node   *name_node;
    Node   *value_node;

    char   *name;
    double value;
};

