#pragma once

#include <zaf/base/windows/com/stream/stream.h>

namespace zaf::internal {
class ApplicationPrivate;
}

namespace zaf {

class URILoader;

class ResourceFactory {
public:
    static ResourceFactory& Instance();

public:
    ~ResourceFactory();

    ResourceFactory(const ResourceFactory&) = delete;
    ResourceFactory& operator=(const ResourceFactory&) = delete;

    Stream LoadURI(std::wstring_view uri);
    Stream LoadURI(std::wstring_view, float dpi);

private:
    friend class internal::ApplicationPrivate;

    explicit ResourceFactory(const std::shared_ptr<URILoader>& custom_uri_loader);

private:
    std::shared_ptr<URILoader> custom_uri_loader_;
};

}