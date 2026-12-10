#include <zaf/io/stream/memory_stream.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/internal/stream/byte_array_stream.h>
#include <zaf/internal/stream/external_memory_stream.h>
#include <zaf/internal/stream/global_mem_stream.h>

namespace zaf {

MemoryStream MemoryStream::Create(std::size_t initial_size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(initial_size));
}


MemoryStream MemoryStream::CreateFromMemory(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(data, size));
}


MemoryStream MemoryStream::CreateOverMemory(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size, false));
}


MemoryStream MemoryStream::CreateOverMemory(void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size, true));
}


MemoryStream MemoryStream::CreateFromGlobalMem(GlobalMem&& global_mem) {
    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(global_mem.Detach(), true, true);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateOverGlobalMem(const GlobalMem& global_mem) {
    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(global_mem.Handle(), false, false);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateOverGlobalMem(GlobalMem& global_mem) {
    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(global_mem.Handle(), true, false);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::FromPtr(COMPtr<IMemoryStream> ptr) {
    ZAF_EXPECT(ptr);
    return MemoryStream{ std::move(ptr) };
}


MemoryStream::MemoryStream(COMPtr<IMemoryStream> ptr) noexcept :
    Stream(ptr),
    ptr_(std::move(ptr)) {

}


const COMPtr<IMemoryStream>& MemoryStream::Ptr() const noexcept {
    return ptr_;
}


const std::byte* MemoryStream::GetBuffer() const {

    LPCVOID buffer{};
    HRESULT result = Ptr()->GetBuffer(&buffer);
    ZAF_THROW_IF_COM_ERROR(result);
    return static_cast<const std::byte*>(buffer);
}

}