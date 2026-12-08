/**
 * @file network.c
 * @brief Network utilities implementation
 */

#include "network.h"
#include "platform.h"
#include "utils.h"
#include <string.h>
#include <stdlib.h>

#ifdef WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <netdb.h>
    #include <unistd.h>
#endif

int check_internet_available(int timeout_ms) {
    // Try to connect to 8.8.8.8 (Google DNS)
    struct sockaddr_in server_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        LOG_ERROR("socket creation failed");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);

    // Set timeout
#ifdef WIN32
    DWORD timeout = (DWORD)timeout_ms;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
#else
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
#endif

    int result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    closesocket(sockfd);

    return (result == 0) ? 1 : 0;
}

int get_network_status(NetworkStatus *status) {
    if (!status) return -1;

    status->is_online = check_internet_available(3000);

    // Get local IP address (simplified)
    char hostname[256] = {0};
    char ip_addr[46] = "0.0.0.0";
    gethostname(hostname, sizeof(hostname));
    struct hostent *he = gethostbyname(hostname);
    if (he) {
        struct in_addr addr;
        memcpy(&addr, he->h_addr_list[0], sizeof(struct in_addr));
        inet_ntop(AF_INET, &addr, ip_addr, sizeof(ip_addr));
    }
    strncpy(status->ip_address, ip_addr, sizeof(status->ip_address) - 1);
    strncpy(status->dns, "8.8.8.8", sizeof(status->dns) - 1);
    status->ping_ms = ping_host("8.8.8.8", 1000);

    return 0;
}

int ping_host(const char *host, int timeout_ms) {
    char cmd[512];
    char output[2048];
    
#ifdef WIN32
    snprintf(cmd, sizeof(cmd), "ping -n 1 -w %d %s", timeout_ms, host);
#else
    snprintf(cmd, sizeof(cmd), "ping -c 1 -W %d %s", timeout_ms / 1000, host);
#endif

    if (execute_command(cmd, output, sizeof(output)) != 0) {
        return -1;
    }

    // Parse ping time from output (simplified)
    // Windows: "Reply from ...: bytes=32 time=xxms TTL=xxx"
    // Linux: "64 bytes from ...: icmp_seq=1 ttl=xxx time=xx ms"
    int time_ms = -1;

#ifdef WIN32
    if (strstr(output, "[=]")) {
        // Find time=xxms
        char *ptr = strstr(output, "time=");
        if (ptr) {
            sscanf(ptr, "time=%dms", &time_ms);
        }
    }
#else
    if (strstr(output, "time")) {
        // Time=xx ms (Linux) or time=<xx> ms
        char *ptr = strstr(output, "time=");
        if (!ptr) ptr = strstr(output, "time=");
        if (ptr) {
            sscanf(ptr, "time=%d ms", &time_ms);
        }
    }
#endif

    return time_ms;
}

int resolve_hostname(const char *hostname, char *ip_buffer, size_t size) {
    if (!hostname || !ip_buffer || size == 0) {
        LOG_ERROR("resolve_hostname: invalid parameters");
        return -1;
    }

    struct hostent *he = gethostbyname(hostname);
    if (!he) {
        LOG_ERROR("gethostbyname failed: hostname=%s", hostname);
        return -1;
    }

    struct in_addr addr;
    memcpy(&addr, he->h_addr_list[0], sizeof(struct in_addr));
    if (!inet_ntop(AF_INET, &addr, ip_buffer, size)) {
        LOG_ERROR("inet_ntop failed: errno=%d", errno);
        return -1;
    }

    return 0;
}

int check_port_open(const char *host, int port, int timeout_ms) {
    if (!host || port <= 0 || port > 65535) {
        LOG_ERROR("check_port_open: invalid parameters");
        return -1;
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        LOG_ERROR("socket creation failed");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // Convert host to IP address if needed
    if (inet_pton(AF_INET, host, &server_addr.sin_addr)) {
        // It's already an IP
    } else {
        // Resolve hostname
        struct hostent *he = gethostbyname(host);
        if (!he) {
            closesocket(sockfd);
            LOG_ERROR("gethostbyname failed");
            return -1;
        }
        memcpy(&server_addr.sin_addr, he->h_addr_list[0], sizeof(struct in_addr));
    }

    // Set timeout
#ifdef WIN32
    DWORD timeout = (DWORD)timeout_ms;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (char *)&timeout, sizeof(timeout));
#else
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
#endif

    int result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    closesocket(sockfd);

    if (result == 0) {
        return 1;
    } else {
        return 0;
    }
}

int scan_ports(const char *host, const int *ports, size_t count, int timeout_ms) {
    int open_count = 0;
    for (size_t i = 0; i < count; i++) {
        if (check_port_open(host, ports[i], timeout_ms) == 1) {
            open_count++;
        }
    }
    return open_count;
}

int shell_exec(const char *command, char *output, size_t output_size) {
    if (!command) return -1;
    return execute_command(command, output, output_size);
}

#ifdef USE_LIBCURL
int curl_get(const char *url, char *output, size_t output_size) {
    if (!url || !output || output_size == 0) return -1;
    // Simplified implementation using libcurl
    // Would need proper libcurl setup
    return -1;
}

int curl_post(const char *url, const char *data, size_t data_len, char *output, size_t output_size) {
    if (!url || !output || output_size == 0) return -1;
    return -1;
}
#endif
