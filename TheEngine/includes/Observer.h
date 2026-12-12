#pragma once
#include <list>
#include <algorithm>


//mon interface observer qui sera utilisé par le LevelComponent pour notifier les observers (ici le GameHUD) du nombre d'ennemis restants et de la vie restante du player
namespace homer {
    template<typename T>
    class Observer
    {
    public:
        virtual ~Observer() = default;
        virtual void OnNotify(const T& value) = 0;
    };

    template<typename T>
    class Subject
    {
    public:
        void AddListener(Observer<T>* observer)
        {
            m_Observers.push_back(observer);
        }

        void RemoveListener(Observer<T>* observer)
        {
            m_Observers.remove(observer);
        }

        void Invoke(const T& value)
        {
            for (Observer<T>* observer : m_Observers)
            {
                observer->OnNotify(value);
            }
        }

    private:
        std::list<Observer<T>*> m_Observers;
    };
}