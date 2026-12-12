
/*
 * Copyright (c) Yichun Zhang (agentzh)
 */


#ifndef _NGX_HTTP_HEADERS_CONTROL_OUTPUT_HEADERS_H_INCLUDED_
#define _NGX_HTTP_HEADERS_CONTROL_OUTPUT_HEADERS_H_INCLUDED_


#include "ngx_http_headers_control_module.h"


/* output header setters and clearers */

ngx_int_t ngx_http_headers_control_exec_output_header(ngx_http_request_t *r,
    ngx_http_headers_control_header_val_t *hv);

char *ngx_http_headers_control_output_header(ngx_conf_t *cf,
    ngx_command_t *cmd, void *conf);


#endif /* _NGX_HTTP_HEADERS_CONTROL_OUTPUT_HEADERS_H_INCLUDED_ */
