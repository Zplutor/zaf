#include <zaf/io/stream/memory_stream.h>
#include <zaf/base/windows/com/com_error.h>
#include <zaf/internal/stream/byte_array_stream.h>
#include <zaf/internal/stream/external_memory_stream.h>
#include <zaf/internal/stream/global_mem_stream.h>

namespace zaf {

MemoryStream MemoryStream::Create(std::size_t initial_size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(initial_size));
}


MemoryStream MemoryStream::CreateCopy(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ByteArrayStream>(data, size));
}


MemoryStream MemoryStream::CreateOnReadOnlyMemory(const void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size, false));
}


MemoryStream MemoryStream::CreateOnWritableMemory(void* data, std::size_t size) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::ExternalMemoryStream>(data, size, true));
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


MemoryStream MemoryStream::CreateOnGlobalMem(const GlobalMem& global_mem) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::GlobalMemStream>(global_mem));
}


MemoryStream MemoryStream::CreateOnGlobalMem(GlobalMem& global_mem) {
    return MemoryStream::FromPtr(MakeCOMPtr<internal::GlobalMemStream>(global_mem));
}


const std::byte* MemoryStream::GetBuffer() const {

    LPCVOID buffer{};
    HRESULT result = Ptr()->GetBuffer(&buffer);
    ZAF_THROW_IF_COM_ERROR(result);
    return static_cast<const std::byte*>(buffer);
}

}