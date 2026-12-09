#include <zaf/io/stream/memory_stream.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/internal/stream/byte_array_stream.h>
#include <zaf/internal/stream/external_memory_stream.h>
#include <zaf/internal/stream/global_mem_stream.h>

namespace zaf {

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


MemoryStream MemoryStream::FromMemory(std::size_t initial_size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(initial_size));
}


MemoryStream MemoryStream::FromMemory(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(data, size));
}


MemoryStream MemoryStream::CreateOnMemory(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size));
}


MemoryStream MemoryStream::CreateOnMemory(void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size));
}


MemoryStream MemoryStream::CreateOnGlobalMem(const GlobalMem& global_mem) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::GlobalMemStream>(global_mem));
}


MemoryStream MemoryStream::CreateOnGlobalMem(GlobalMem& global_mem) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::GlobalMemStream>(global_mem));
}


std::span<const std::byte> MemoryStream::GetBuffer() const {

    LPCVOID buffer{};
    SIZE_T size{};
    HRESULT result = Ptr()->GetBuffer(&buffer, &size);
    ZAF_THROW_IF_COM_ERROR(result);

    return std::span<const std::byte>{
        reinterpret_cast<const std::byte*>(buffer),
        static_cast<std::size_t>(size),
    };
}

}