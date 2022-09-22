#include <string>
#include <memory>
#include <vector>
#include <iostream>
#include <stdio.h>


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


class ComponentDetector : public Component
{
public:
    ComponentDetector(const std::string& name, size_t p_width, size_t p_height)
        : Component(name)
        , width (p_width)
        , height (p_height)
    {}

    size_t width;
    size_t height;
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

