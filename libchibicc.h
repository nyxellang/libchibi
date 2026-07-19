#ifndef LIBCHIBICC_H
#define LIBCHIBICC_H

#include <stdbool.h>
#include <stddef.h>
#include "chibicc.h"

typedef enum {
    BTY_VOID,
    BTY_BOOL,
    BTY_CHAR,
    BTY_UCHAR,
    BTY_SHORT,
    BTY_USHORT,
    BTY_INT,
    BTY_UINT,
    BTY_LONG,
    BTY_ULONG,
    BTY_FLOAT,
    BTY_DOUBLE,
    BTY_LDOUBLE,
} BaseType;

typedef struct {
    char* init_data;
    Relocation* rel;
} GlobalInit;

typedef struct {
    char* name;
    long addend;
} PtrInitData;

typedef struct {
    Type* union_type;
    Type* data_type;
    void* data;
} UnionInitData;

extern bool opt_fpic;
extern bool opt_fcommon;
extern DebugFile *debug_files;
extern int debug_file_count;

extern int case_count;
extern int label_count;

Type* get_expression_type(Node* expression);
long get_type_size(Type* type);
Type* get_return_type(Type* func_type);
Type* create_base_type(BaseType type);
Type* create_enum_type();
Type* create_ptr_type(Type* type);
Type* create_function_type_full(Type* return_ty, Type** params, bool is_variadic);
Type* create_function_type(Type* return_ty, Type** params);
Type* create_array_type(Type* type, size_t len);
Type* create_variable_length_array_type(Type* type, Node* len_node);

void append_unpacked_struct_type_member(Member** list, Type* type);
void append_unpacked_struct_bitfield_member(Member** list, Type* type, size_t width);
void append_packed_struct_type_member(Member** list, Type* type);
void append_packed_struct_bitfield_member(Member** list, Type* type, size_t width);
void append_union_member_type(Member** list, Type* type);

Type* create_struct_type_full(Member** members, bool is_packed);
Type* create_struct_type(Member** members);
Type* create_union_type_full(Member** members, bool is_packed);
Type* create_union_type(Member** members);

void append_type(Type** list, Type* type);
Type* get_block_type(Node* block_node);
void traverse_node(Node* node, Obj* function);

Obj* create_function_definition_full(char* name, Type* func_type, int argc, char* argv[], int localc, Type** local_types, char* local_names[], Node* body_node, bool is_variadic, bool is_local, bool is_static, bool is_inline, bool is_live);
Obj* create_function_definition(char* name, Type* func_type, int argc, char* argv[], int localc, Type** local_types, char* local_names[], Node* body_node);
Obj* create_function_declaration_full(char* name, Type* func_type, bool is_static);
Obj* create_function_declaration(char* name, Type* func_type);

GlobalInit create_base_type_initialiser(void* data, size_t size);
GlobalInit create_ptr_initialiser(PtrInitData data);
GlobalInit create_struct_initialiser(Type* type, void* data[]);
GlobalInit create_union_initialiser(UnionInitData data);
GlobalInit create_array_initialiser(Type* type, void* data);

Obj* create_global_variable_definition_full(char* name, Type* type, GlobalInit initialiser, bool is_static, bool is_tls);
Obj* create_global_variable_definition(char* name, Type* type, GlobalInit initialiser);
Obj* create_global_variable_declaration_full(char* name, Type* type, bool is_static, bool is_tls, bool is_extern);
Obj* create_global_variable_declaration(char* name, Type* type);

void append_object(Obj** list, Obj* object);
bool bubble_greater(Obj* a, Obj* b);
bool bubble_pass(Obj** list);
void resection_objects(Obj** list);

void register_debug_files(DebugFile *files, int count);
void set_fpic(bool enabled);
void set_fcommon(bool enabled);
void cProg(Obj** prog, char *output_file);
void aProg(Obj** prog, char *output_file);

Node* create_null_expression_node(int file_num, int line_num);
Node* create_add_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_sub_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_mul_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_div_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_neg_node(Node* value, int file_num, int line_num);
Node* create_mod_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_bit_and_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_bit_or_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_bit_xor_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_shl_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_shr_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_eq_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_ne_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_lt_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_le_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_gt_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_ge_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_ass_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_cond_node(Node* cond_node, Node* then_node, Node* else_node, int file_num, int line_num);
Node* create_comma_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_member_node(Node* struct_node, Type* struct_union_type, int member_idx, int file_num, int line_num);
Node* create_addr_node(Node* value, int file_num, int line_num);
Node* create_deref_node(Node* value, int file_num, int line_num);
Node* create_not_node(Node* value, int file_num, int line_num);
Node* create_bit_not_node(Node* value, int file_num, int line_num);
Node* create_logic_and_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_logic_or_node(Node* lhs, Node* rhs, int file_num, int line_num);
Node* create_return_node(Node* value, int file_num, int line_num);
Node* create_if_node(Node* cond_node, Node* then_node, int file_num, int line_num);
Node* create_expression_stmt_node(Node* expression_node, int file_num, int line_num);
Node* create_if_else_node(Node* cond_node, Node* then_node, Node* else_node, int file_num, int line_num);
Node* create_while_node(Node* cond_node, Node* body_node, int file_num, int line_num, char** brk_label, char** cont_label);
Node* create_for_node(Node* init_node, Node* cond_node, Node* inc_node, Node* body_node, int file_num, int line_num, char** brk_label, char** cont_label);
Node* create_do_node(Node *body_node, Node *cond_node, int file_num, int line_num, char **brk_label, char **cont_label);
Node* create_block_node(Node** body_node_list, int file_num, int line_num);
Node* create_case_node(int begin, int end, Node** body_node_list, int file_num, int line_num, char** label);
Node* create_default_case_node(Node** body_node_list, int file_num, int line_num, char** label);
Node* create_switch_node(Node** cases_node_list, Node* cond_node, int file_num, int line_num, char** brk_label);
char** create_unique_label();
Node* create_goto_node(char** unique_label, int file_num, int line_num);
Node* create_label_node(char** unique_label, int file_num, int line_num);
Node* create_label_val_node(char** unique_label, int file_num, int line_num);
Node* create_goto_expr_node(Node* expr_node, int file_num, int line_num);
Node* create_function_node(Obj* function, int file_num, int line_num);
Node* create_local_var_node(char* name, int file_num, int line_num);
Node* create_global_var_node(Obj* global_var, char* name, int file_num, int line_num);
Node* create_funcall_node(Node* function_node, Type* function_type, Node** arg_node_list, int file_num, int line_num);
Node* create_block_expression_node(Node** body_node_list, int file_num, int line_num);
Node* create_char_literal_node(char value, int file_num, int line_num);
Node* create_short_literal_node(short value, int file_num, int line_num);
Node* create_int_literal_node(int value, int file_num, int line_num);
Node* create_long_literal_node(long value, int file_num, int line_num);
Node* create_float_literal_node(float value, int file_num, int line_num);
Node* create_double_literal_node(double value, int file_num, int line_num);
Node* create_long_double_literal_node(long double value, int file_num, int line_num);
Node* create_c_cast_node(Type* target_type, Node* expression, int file_num, int line_num);
Node* create_memzero_node(Node* address_expression, long byte_width, int file_num, int line_num);
Node* create_asm_node(char* asm_str, int file_num, int line_num);
Node* create_atomic_cas_node(Node* ptr, Node* expected, Node* desired, int file_num, int line_num);
Node* create_atomic_exchange_node(Node* ptr, Node* new, int file_num, int line_num);
FILE *open_file(char *path);
void append_node(Node** list, Node* node);

char get_char_literal_from_node(Node* node);
short get_short_literal_from_node(Node* node);
int get_int_literal_from_node(Node* node);
long get_long_literal_from_node(Node* node);
float get_float_literal_from_node(Node* node);
double get_double_literal_from_node(Node* node);
long double get_long_double_literal_from_node(Node* node);
BaseType get_literal_node_type(Node* node);

#endif
