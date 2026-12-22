#pragma once

#include <filesystem>
#include "Bottleneck/Core/Core.h"

namespace Bottleneck {
    class Texture {
    public:
        virtual ~Texture() = default;

        [[nodiscard]] virtual uint32_t getWidth() const = 0;
        [[nodiscard]] virtual uint32_t getHeight() const = 0;
        [[nodiscard]] virtual uint32_t getRendererID() const = 0;

        virtual void setData(void* data, uint32_t size) = 0;

        virtual void bind(uint32_t slot) const = 0;

        [[nodiscard]] virtual bool isLoaded() const = 0;
        [[nodiscard]] virtual const std::string& getName() const = 0;
        [[nodiscard]] virtual const std::filesystem::path& getPath() const = 0;

        virtual bool operator==(const Texture& other) const = 0;
    };

    class Texture2D : public Texture {
    public:
        static Ref<Texture2D> Create(const std::string& name, uint32_t width, uint32_t height);
        static Ref<Texture2D> Create(const std::filesystem::path& path);
    };

    class TextureLibrary {
        inline static std::unordered_map<std::string, Ref<Texture2D>> s_textures = {};

    public:
        static void Add(const Ref<Texture2D>& texture);
        static Ref<Texture2D> Load(const std::filesystem::path& filepath);
        static Ref<Texture2D> Get(const std::string& name);
        static void Clear();
    };
}
