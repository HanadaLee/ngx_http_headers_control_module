/*
 * Copyright (c) Yichun Zhang (agentzh)
 */


#ifndef _NGX_HTTP_HEADERS_CONTROL_MODULE_H_INCLUDED_
#define _NGX_HTTP_HEADERS_CONTROL_MODULE_H_INCLUDED_


#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>
#include <assert.h>


#if (NGX_EXPR)
#include <ngx_http_expr_module.h>
#endif


typedef enum {
    ngx_http_headers_control_opcode_set,
    ngx_http_headers_control_opcode_clear,
    ngx_http_headers_control_opcode_add,
    ngx_http_headers_control_opcode_append,
    ngx_http_headers_control_opcode_rewrite,
    ngx_http_headers_control_opcode_pass
} ngx_http_headers_control_opcode_e;


typedef struct {
    ngx_uint_t                             *bits;
    ngx_uint_t                              size;
    ngx_uint_t                              word;
} ngx_http_headers_control_bitmap_t;


typedef struct {
    ngx_array_t                            *headers_in;
    ngx_array_t                            *headers_out;
    ngx_uint_t                              headers_in_cnt;
    ngx_uint_t                              headers_out_cnt;
} ngx_http_headers_control_loc_conf_t;


typedef struct {
    ngx_int_t                               postponed_to_phase_end;
    ngx_int_t                               requires_filter;
    ngx_int_t                               requires_handler;
} ngx_http_headers_control_main_conf_t;


typedef struct ngx_http_headers_control_header_val_s
    ngx_http_headers_control_header_val_t;


typedef ngx_int_t (*ngx_http_headers_control_set_header_pt)(
    ngx_http_request_t *r,
    ngx_http_headers_control_header_val_t *hv, ngx_str_t *value);


typedef struct {
    ngx_str_t                               name;
    ngx_uint_t                              offset;
    ngx_http_headers_control_set_header_pt  handler;
} ngx_http_headers_control_set_header_t;


struct ngx_http_headers_control_header_val_s {
    ngx_http_complex_value_t                value;
    ngx_uint_t                              hash;
    ngx_str_t                               key;
    ngx_http_headers_control_set_header_pt  handler;
    ngx_uint_t                              offset;
    ngx_http_headers_control_opcode_e       opcode;
#if (NGX_EXPR)
    ngx_expr_when_id_t                      expr_id;
#else
    ngx_http_complex_value_t               *filter;
    ngx_flag_t                              negative;
#endif
    ngx_flag_t                              next;
    ngx_uint_t                              slot;
    unsigned                                wildcard:1;
};


extern ngx_module_t  ngx_http_headers_control_module;


#ifndef ngx_str_set
#define ngx_str_set(str, text)                                               \
        (str)->len = sizeof(text) - 1; (str)->data = (u_char *) text
#endif


#define ngx_http_headers_control_assert(a)  assert(a)


#ifndef ngx_isspace
#define ngx_isspace(c)                                                       \
        ((c) == ' ' || (c) == '\t' || (c) == CR || (c) == LF)
#endif


#endif /* _NGX_HTTP_HEADERS_CONTROL_MODULE_H_INCLUDED_ */
