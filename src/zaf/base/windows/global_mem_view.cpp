#include <zaf/base/windows/global_mem_view.h>

namespace zaf {

GlobalMemView::GlobalMemView() noexcept {

}


GlobalMemView::GlobalMemView(HGLOBAL handle) noexcept : global_mem_(handle) {

}


GlobalMemView::~GlobalMemView() {
    Discard();
}


GlobalMemView::GlobalMemView(GlobalMemView&& other) noexcept : 
    global_mem_(std::move(other.global_mem_)) {

}


GlobalMemView& GlobalMemView::operator=(GlobalMemView&& other) noexcept {
    if (this != &other) {
        Discard();
        global_mem_ = std::move(other.global_mem_);
    }
    return *this;
}


void GlobalMemView::Discard() {
    auto discarded = global_mem_.Detach();
}


GlobalMemView::operator bool() const noexcept {
    return static_cast<bool>(global_mem_);
}


const GlobalMem& GlobalMemView::operator*() const noexcept {
    return global_mem_;
}


const GlobalMem* GlobalMemView::operator->() const noexcept {
    return &global_mem_;
}

}
