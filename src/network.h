/**
 * @file network.h
 * @brief Network utilities for RED TEAM PLATFORM
 */

#ifndef REDTEAM_NETWORK_H
#define REDTEAM_NETWORK_H

// Common network operations
typedef struct {
    int is_online;
    char ip_address[46];  // IPv6 max
    char dns[64];
    unsigned long ping_ms;
} NetworkStatus;

/**
 * @brief Check if internet is available
 * @param timeout_ms timeout in milliseconds
 * @return 1 if online, 0 if offline, -1 on error
 */
int check_internet_available(int timeout_ms);

/**
 * @brief Get network status
 * @param status pointer to NetworkStatus struct to populate
 * @return 0 on success, -1 on error
 */
int get_network_status(NetworkStatus *status);

/**
 * @brief Ping a host
 * @param host hostname or IP
 * @param timeout_ms timeout in milliseconds
 * @return ping time in ms, or -1 if unreachable
 */
int ping_host(const char *host, int timeout_ms);

/**
 * @brief Resolve a hostname to IP address
 * @param hostname hostname to resolve
 * @param ip_buffer output buffer for IP string
 * @param size buffer size
 * @return 0 on success, -1 on error
 */
int resolve_hostname(const char *hostname, char *ip_buffer, size_t size);

/**
 * @brief Check if a port is open (TCP)
 * @param host target host
 * @param port target port
 * @param timeout_ms timeout in milliseconds
 * @return 1 if open, 0 if closed, -1 on error
 */
int check_port_open(const char *host, int port, int timeout_ms);

/**
 * @brief Scan a range of ports
 * @param host target host
 * @param ports array of ports
 * @param count number of ports
 * @param timeout_ms timeout per port
 * @return number of open ports found
 */
int scan_ports(const char *host, const int *ports, size_t count, int timeout_ms);

/**
 * @brief Execute a shell command and return output
 * @param command command to execute
 * @param output output buffer
 * @param output_size size of output buffer
 * @return 0 on success, -1 on failure
 */
int shell_exec(const char *command, char *output, size_t output_size);

/**
 * @brief Curl get content from URL
 * @param url URL to fetch
 * @param output output buffer
 * @param output_size size of output buffer
 * @return HTTP status code, or -1 on error
 */
int curl_get(const char *url, char *output, size_t output_size);

/**
 * @brief Curl post content to URL
 * @param url URL to post to
 * @param data POST data
 * @param data_len length of data
 * @param output output buffer
 * @param output_size size of output buffer
 * @return HTTP status code, or -1 on error
 */
int curl_post(const char *url, const char *data, size_t data_len, char *output, size_t output_size);

#endif // REDTEAM_NETWORK_H
