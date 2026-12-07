#pragma once

#include <zaf/base/error/precondition_error.h>
#include <zaf/base/flags_enum.h>
#include <zaf/base/windows/com/com_ptr.h>
#include <zaf/graphic/wic/bitmap_source.h>

namespace zaf::wic {

class Palette;

class Bitmap : public BitmapSource {
public:
    class Lock {
    public:
        static Lock FromPtr(COMPtr<IWICBitmapLock> ptr) {
            ZAF_EXPECT(ptr);
            return Lock{ std::move(ptr) };
        }

        const COMPtr<IWICBitmapLock>& Ptr() const noexcept {
            return ptr_;
        }

        Size GetSize() const;

        std::uint32_t GetStride() const;

        void GetDataPointer(std::uint8_t*& data_pointer, std::size_t& data_size) const;

    protected:
        explicit Lock(COMPtr<IWICBitmapLock> ptr) noexcept : ptr_(std::move(ptr)) { }

    private:
        COMPtr<IWICBitmapLock> ptr_;
    };

    enum LockFlag {
        Read = WICBitmapLockRead,
        Write = WICBitmapLockWrite,
    };

public:
    static Bitmap FromPtr(COMPtr<IWICBitmap> ptr) {
        ZAF_EXPECT(ptr);
        return Bitmap{ std::move(ptr) };
    }
    
    void SetResolution(double x, double y);

    void SetPalette(const Palette& palette);

    Lock GetLock(const Rect& rect, LockFlag flags);

    const COMPtr<IWICBitmap>& Ptr() const noexcept {
        return ptr_;
    }

protected:
    explicit Bitmap(COMPtr<IWICBitmap> ptr) noexcept :
        BitmapSource(ptr),
        ptr_(std::move(ptr)) { }

private:
    COMPtr<IWICBitmap> ptr_;
};


ZAF_ENABLE_FLAGS_ENUM(Bitmap::LockFlag);

}