// Hurtip security policy test fixtures.
// Static analysis only. Never compile or execute.

void test_command_execution() {
    // ruleid: hurtip-sec-001-command-execution
    system("echo security-test");

    // ruleid: hurtip-sec-001-command-execution
    std::system("echo security-test");

    // ruleid: hurtip-sec-001-command-execution
    popen("echo security-test", "r");
}

void test_process_creation() {
    // ruleid: hurtip-sec-002-process-creation
    fork();

    // ruleid: hurtip-sec-002-process-creation
    vfork();
}

void test_network_access() {
    // ruleid: hurtip-sec-003-network-access
    socket(0, 0, 0);

    // ruleid: hurtip-sec-003-network-access
    curl_easy_perform(nullptr);
}

void test_dynamic_library() {
    // ruleid: hurtip-sec-004-dynamic-library
    dlopen("test-library", 0);

    // ruleid: hurtip-sec-004-dynamic-library
    LoadLibraryA("test-library");
}

void test_safe_operations() {
    // ok: hurtip-sec-001-command-execution
    printf("Hello Hurtip");

    // ok: hurtip-sec-002-process-creation
    int result = 10 + 20;

    // ok: hurtip-sec-003-network-access
    std::string message = "Hello";

    // ok: hurtip-sec-004-dynamic-library
    int value = 42;
}

void test_environment_access() {
    // ruleid: hurtip-sec-005-environment-access
    getenv("HURTIP_TEST");

    // ruleid: hurtip-sec-005-environment-access
    std::getenv("HURTIP_TEST");

    // ok: hurtip-sec-005-environment-access
    std::string value = "HURTIP_TEST";
}

void test_file_deletion() {
    // ruleid: hurtip-sec-006-file-deletion
    std::filesystem::remove("test.txt");

    // ruleid: hurtip-sec-006-file-deletion
    std::filesystem::remove_all("test-directory");

    // ruleid: hurtip-sec-006-file-deletion
    unlink("test.txt");

    // ok: hurtip-sec-006-file-deletion
    std::filesystem::exists("test.txt");
}

void test_permission_change() {
    // ruleid: hurtip-sec-007-permission-change
    chmod("test.txt", 0600);

    // ruleid: hurtip-sec-007-permission-change
    std::filesystem::permissions("test.txt", permissions);

    // ok: hurtip-sec-007-permission-change
    std::filesystem::status("test.txt");
}
