#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <exception>


class Component
{
public:
    Component(const std::string& name) : m_name(name) {}
    std::string getName() const { return m_name; }
    void setName(std::string name) { m_name = name; }

    virtual ~Component() = default;

private:
    std::string m_name;
};

template<typename T>
class Image
{
public:
    std::vector<T> data;

public:
    Image(size_t _width, size_t _height) : data(_width*_height, 0), m_width(_width), m_height(_height) {}
    size_t getWidth() const { return m_width; }
    size_t getHeight() const { return m_height; }

private:
    size_t m_width;
    size_t m_height;
};

class ComponentDetector : public Component
{
public:
    size_t width;
    size_t height;

    ComponentDetector(const std::string& name, size_t p_width, size_t p_height)
        : Component(name)
        , width (p_width)
        , height (p_height)
        , m_data (width, height)
    {}

    void setPixel(size_t x, size_t y, unsigned char value)
    {
        m_data.data[x * height + y] = value;
    }

    void setImage(const Image<unsigned char>& image)
    {
        if (image.getHeight() == height && image.getWidth() == width)
        {
            m_data = image;
        }
        else
        {
            throw std::runtime_error("wrong dimensions");
        }
    }

    Image<unsigned char> getImage()
    {
        return m_data;
    }


private:
    Image<unsigned char> m_data;
};


class ComponentLens : public Component
{
public:
    ComponentLens(const std::string& name, double n)
        : Component(name)
        , refractive_index(n)
    {}

    double refractive_index;
};


class Scene
{
public:

    Scene() {}

    void addComponent(std::shared_ptr<Component> cmp)
    {
        m_components.push_back(cmp);
    }

    void buildAndRun()
    {
        std::cout << "building and running" << std::endl;
    }

    std::shared_ptr<Component> getComponent(std::size_t i)
    {
        return m_components[i];
    }

    std::size_t componentCount() const
    {
        return m_components.size();
    }

    std::string to_string()
    {
        std::string ret = "Scene with " + std::to_string(m_components.size()) + " components called";
        for (const auto& c : m_components)
        {
            ret += " " + c->getName();
        }
        return ret;
    }

private:
    std::vector<std::shared_ptr<Component>> m_components;
};


int add(int i, int j) {
    return i + j;
}

