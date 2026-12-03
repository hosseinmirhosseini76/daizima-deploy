# GA4 first-party measurement path (origin gateway, no Cloudflare proxy required).
# Browser → https://daizima.com/metrics/... → https://G-SMV686PG1P.fps.goog/metrics/...
# Keep the /metrics prefix (do not rewrite it away). IPv4-only resolver (origin IPv6 to fps is broken).
# Health: GET /metrics/healthy → "ok"
#
# Service worker iframe is not published on fps.goog (Lighthouse console 404).
# Serve /metrics/_/service_worker/* from googletagmanager and allow the
# /metrics/_/service_worker scope. Longer prefix wins over location /metrics/.
#
# Production path: /etc/nginx/snippets/daizima-ga4-first-party.inc
# (included from sites-enabled/daizima-frontend). Backup before edits.

location ^~ /metrics/_/service_worker/ {
    resolver 1.1.1.1 8.8.8.8 ipv6=off valid=300s;
    # Variable host: a literal proxy_pass is resolved at nginx start and takes the whole site down if DNS is briefly down.
    set $gtm_host www.googletagmanager.com;
    rewrite ^/metrics/_/service_worker/(.*)$ /static/service_worker/$1 break;
    proxy_pass https://$gtm_host$uri$is_args$args;
    proxy_http_version 1.1;
    proxy_ssl_server_name on;
    proxy_ssl_name www.googletagmanager.com;
    proxy_set_header Host www.googletagmanager.com;
    proxy_hide_header Service-Worker-Allowed;
    add_header Service-Worker-Allowed "/metrics/_/service_worker" always;
    add_header Cache-Control "public, max-age=86400" always;
}

location ^~ /metrics/ {
    resolver 1.1.1.1 8.8.8.8 ipv6=off valid=300s;
    set $ga4_fps_host G-SMV686PG1P.fps.goog;
    proxy_pass https://$ga4_fps_host;
    proxy_http_version 1.1;
    proxy_ssl_server_name on;
    proxy_ssl_name G-SMV686PG1P.fps.goog;
    proxy_set_header Host G-SMV686PG1P.fps.goog;
    proxy_set_header X-Real-IP $remote_addr;
    proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
    proxy_set_header X-Forwarded-Country IR;
    proxy_buffering off;
    proxy_connect_timeout 10s;
    proxy_read_timeout 30s;
    add_header Cache-Control "no-store" always;
    add_header X-GA4-Proxy fps always;
}
