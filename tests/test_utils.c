#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Include core modules
#include "../src/core/utils.h"
#include "../src/core/config.h"
#include "../src/core/logger.h"
#include "../src/core/redteam.h"

// Basic utility tests
void test_rt_is_valid_ip() {
    assert(rt_is_valid_ip("127.0.0.1") == 1);
    assert(rt_is_valid_ip("192.168.1.0") == 1);
    assert(rt_is_valid_ip("256.256.256.256") == 0);
    assert(rt_is_valid_ip(NULL) == 0);
    printf("[PASS] test_rt_is_valid_ip\n");
}

void test_rt_file_exists() {
    // Test file existence
    assert(rt_file_exists("/etc/passwd") == 1);
    assert(rt_file_exists("/nonexistent_file") == 0);
    assert(rt_file_exists(NULL) == 0);
    printf("[PASS] test_rt_file_exists\n");
}

void test_rt_compute_md5() {
    const char* data = "hello";
    char* hash = rt_compute_md5((const unsigned char*)data, strlen(data));
    assert(hash != NULL);
    // Expected: 5d41402abc4b2a76b9719d911017c592
    assert(strcmp(hash, "5d41402abc4b2a76b9719d911017c592") == 0);
    printf("[PASS] test_rt_compute_md5\n");
}

void test_rt_generate_uuid() {
    char uuid1[37], uuid2[37];
    strncpy(uuid1, rt_generate_uuid(), sizeof(uuid1) - 1);
    uuid1[sizeof(uuid1) - 1] = '\0';
    // Небольшая задержка гарантирует, что следующий UUID будет отличаться
    rt_wait_ms(10);
    strncpy(uuid2, rt_generate_uuid(), sizeof(uuid2) - 1);
    uuid2[sizeof(uuid2) - 1] = '\0';
    assert(uuid1[0] != '\0');
    assert(uuid2[0] != '\0');
    // Налоговые UUID должны быть разными
    assert(strcmp(uuid1, uuid2) != 0);
    printf("[PASS] test_rt_generate_uuid\n");
}

void test_config_default_create() {
    rt_config_t* cfg = config_default_create();
    assert(cfg != NULL);
    assert(strcmp(cfg->general_language, "ru") == 0);
    assert(cfg->profiles.arm_mini_parallel_threads == 2);
    assert(cfg->profiles.arm_full_parallel_threads == 4);
    assert(cfg->egress_control.egress_guard_mode == RT_PERM_ALLOWED);
    config_destroy(cfg);
    printf("[PASS] test_config_default_create\n");
}

void test_rt_string_trim() {
    char str1[] = "  hello  ";
    char str2[] = "world";
    char str3[] = "  ";
    assert(rt_string_trim(str1) == str1);
    assert(rt_string_equals(str1, "hello") == 1);
    assert(rt_string_trim(str2) == str2);
    assert(rt_string_trim(str3) == str3);
    assert(strcmp(str3, "") == 0);
    printf("[PASS] test_rt_string_trim\n");
}

void test_rt_array_add() {
    char* arr[10];
    int count = 0, capacity = 10;
    assert(rt_array_add(arr, &count, &capacity, "test") == 0);
    assert(count == 1);
    assert(rt_array_add(arr, &count, &capacity, "another") == 0);
    assert(count == 2);
    rt_array_clear(arr, &count);
    assert(count == 0);
    printf("[PASS] test_rt_array_add\n");
}

int main() {
    printf("=== Running RED TEAM Platform Unit Tests ===\n\n");

    test_rt_is_valid_ip();
    test_rt_file_exists();
    test_rt_compute_md5();
    test_rt_generate_uuid();
    test_config_default_create();
    test_rt_string_trim();
    test_rt_array_add();

    printf("\nAll unit tests passed!\n");
    return 0;
}

