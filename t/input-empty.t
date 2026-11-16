use Test::Nginx::Socket 'no_plan';

repeat_each(2);

add_block_preprocessor {
    my $block = shift;

    $block->set_value('tcp_listen', 1985);
    $block->set_value('tcp_query_auto_timeout', 0.05);
    $block->set_value('tcp_reply', sub {
        my $request = shift;
        my @values = $request =~ /^X-Probe: *([^\r\n]*)\r?$/gmi;
        my $body = @values ? join('|', @values) . "\n" : "absent\n";

        return "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: "
            . length($body) . "\r\n\r\n" . $body;
    });
    $block->set_value('no_error_log', "[error]\n[alert]");
};

run_tests();

__DATA__

=== TEST 1: empty literal does not add an absent request header
--- config
    location /t {
        request_header_control append X-Probe "";
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
absent

=== TEST 2: empty variable does not add an absent request header
--- config
    location /t {
        request_header_control append X-Probe $arg_value;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
absent

=== TEST 3: empty literal preserves existing duplicate request headers
--- config
    location /t {
        request_header_control append X-Probe "";
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- more_headers
X-Probe: first
X-Probe: second
--- response_body
first|second

=== TEST 4: empty variable preserves existing duplicate request headers
--- config
    location /t {
        request_header_control append X-Probe $arg_value;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- more_headers
X-Probe: first
X-Probe: second
--- response_body
first|second

=== TEST 5: a nonempty value is still appended
--- config
    location /t {
        request_header_control append X-Probe $arg_value;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t?value=new
--- more_headers
X-Probe: first
X-Probe: second
--- response_body
first|second|new

=== TEST 6: empty literal leaves no entry that blocks a following add
--- config
    location /t {
        request_header_control append -n X-Probe "";
        request_header_control add X-Probe fallback;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
fallback

=== TEST 7: empty variable leaves no entry that blocks a following add
--- config
    location /t {
        request_header_control append -n X-Probe $arg_value;
        request_header_control add X-Probe fallback;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
fallback

=== TEST 8: nonempty append after an empty append
--- config
    location /t {
        request_header_control append -n X-Probe "";
        request_header_control append X-Probe new;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
new

=== TEST 9: setting an empty value still removes existing request headers
--- config
    location /t {
        request_header_control set X-Probe "";
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- more_headers
X-Probe: first
X-Probe: second
--- response_body
absent

=== TEST 10: clear still removes existing request headers
--- config
    location /t {
        request_header_control clear X-Probe;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- more_headers
X-Probe: first
X-Probe: second
--- response_body
absent

=== TEST 11: empty literal with unbuffered proxying
--- config
    location /t {
        request_header_control append X-Probe "";
        proxy_buffering off;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- more_headers
X-Probe: retained
--- response_body
retained

=== TEST 12: empty variable with unbuffered proxying
--- config
    location /t {
        request_header_control append X-Probe $arg_value;
        proxy_buffering off;
        proxy_pass http://127.0.0.1:1985;
    }
--- request
GET /t
--- response_body
absent
