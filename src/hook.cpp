#include "hook.h"

namespace libwemeet_migration {

uintptr_t rel(ptrdiff_t offset) {
    return get_module_base("libwemeet_migration.so") + offset;
}

} // namespace libwemeet_migration

namespace libwemeet_app_sdk {

uintptr_t rel(ptrdiff_t offset) {
    return get_module_base("libwemeet_app_sdk.so") + offset;
}

} // namespace libwemeet_app_sdk

namespace states {

bool flag_1 = false;

}


HOOK(int, main, int argc, char** argv) {
    std::println("Helper has been successfully injected!");
    return origin(argc, argv);
}

HOOK(
    void*,
    _ZN4base3log8PrintLogEONSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_iS7_iS7_,
    [[maybe_unused]] std::string& unk_1,
    std::string&                  file_name,
    int                           line_number,
    std::string&                  func_name,
    int                           level,
    std::string&                  message
) {
    std::println(
        "<{}> ({}:{}:{}) {}",
        level,
        file_name,
        line_number,
        func_name,
        message
    );
    return nullptr;
}

HOOK_ADDR(
    void*,
    hidden_window_show_toolbar,
    libwemeet_migration::rel(0x351F40),
    void* a1,
    void* a2
) {
    states::flag_1 = true;
    origin(a1, a2);
    states::flag_1 = false;
    return nullptr;
}

HOOK(void*, _ZN13AppBaseQTView10SetVisibleEb, void* a1, bool a2) {
    if (states::flag_1) {
        return nullptr;
    }
    return origin(a1, a2);
}

HOOK_ADDR(void, leave_immersive_mode, libwemeet_app_sdk::rel(0xC15640)) {}

HOOK_ADDR(void, enter_immersive_mode, libwemeet_app_sdk::rel(0xC13D50)) {}
