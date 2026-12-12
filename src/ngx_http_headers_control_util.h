/*
 * Copyright (c) Yichun Zhang (agentzh)
 */


#ifndef _NGX_HTTP_HEADERS_CONTROL_UTIL_H_INCLUDED_
#define _NGX_HTTP_HEADERS_CONTROL_UTIL_H_INCLUDED_


#include "ngx_http_headers_control_module.h"


#define ngx_http_headers_control_hash_literal(s)                             \
    ngx_http_headers_control_hash_str((u_char *) s, sizeof(s) - 1)


static ngx_inline ngx_uint_t
ngx_http_headers_control_hash_str(u_char *src, size_t n)
{
    ngx_uint_t  key;

    key = 0;

    while (n--) {
        key = ngx_hash(key, *src);
        src++;
    }

    return key;
}


extern ngx_uint_t  ngx_http_headers_control_location_hash;


ngx_int_t ngx_http_headers_control_parse_header(ngx_conf_t *cf,
    ngx_str_t *cmd_name, ngx_str_t *key, ngx_str_t *value,
    ngx_http_headers_control_header_val_t *hv,
    ngx_http_headers_control_opcode_e opcode,
    ngx_http_headers_control_set_header_t *handlers);

char *ngx_http_headers_control_parse_directive(ngx_conf_t *cf,
    ngx_command_t *ngx_cmd, void *conf,
    ngx_http_headers_control_set_header_t *handlers,
    ngx_flag_t is_input);

ngx_int_t ngx_http_headers_control_rm_header_helper(ngx_list_t *l,
    ngx_list_part_t *cur, ngx_uint_t i);

void ngx_http_headers_control_index(ngx_array_t *headers,
    ngx_uint_t *count, ngx_uint_t i);
ngx_int_t ngx_http_headers_control_bitmap_init(
    ngx_http_headers_control_bitmap_t *bm, ngx_uint_t size,
    ngx_pool_t *pool);
void ngx_http_headers_control_bitmap_set(
    ngx_http_headers_control_bitmap_t *bm, ngx_uint_t bit);
ngx_int_t ngx_http_headers_control_bitmap_isset(
    ngx_http_headers_control_bitmap_t *bm, ngx_uint_t bit);

#endif /* _NGX_HTTP_HEADERS_CONTROL_UTIL_H_INCLUDED_ */
