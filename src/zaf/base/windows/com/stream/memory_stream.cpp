#include <zaf/base/windows/com/stream/memory_stream.h>
#include <zaf/base/error/precondition_error.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/base/windows/com/stream/internal/byte_array_stream.h>
#include <zaf/base/windows/com/stream/internal/external_memory_stream.h>
#include <zaf/base/windows/com/stream/internal/global_mem_stream.h>

namespace zaf {

MemoryStream MemoryStream::Create(std::size_t initial_size) {
    auto ptr = MakeCOMPtr<internal::ByteArrayStream>(initial_size, StreamAccessMode::ReadWrite);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateFromMemory(
    const void* data,
    std::size_t size,
    StreamAccessMode access_mode) {

    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(data, size, access_mode));
}


MemoryStream MemoryStream::CreateOverMemory(const void* data, std::size_t size) {
    auto ptr = MakeCOMPtr<internal::ExternalMemoryStream>(data, size, StreamAccessMode::Read);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateOverMemory(
    void* data, 
    std::size_t size, 
    StreamAccessMode access_mode) {

    auto ptr = MakeCOMPtr<internal::ExternalMemoryStream>(data, size, access_mode);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateFromGlobalMem(
    GlobalMem&& global_mem,
    StreamAccessMode access_mode) {

    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(global_mem.Detach(), access_mode, true);
    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateOverGlobalMem(const GlobalMem& global_mem) {

    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(
        global_mem.Handle(), 
        StreamAccessMode::Read, 
        false);

    return MemoryStream::FromPtr(std::move(ptr));
}


MemoryStream MemoryStream::CreateOverGlobalMem(
    GlobalMem& global_mem,
    StreamAccessMode access_mode) {

    auto ptr = MakeCOMPtr<internal::GlobalMemStream>(global_mem.Handle(), access_mode, false);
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