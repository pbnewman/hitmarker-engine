#pragma once

#include <entt/entt.hpp>

namespace hitmarker {

// Game events
struct PlayerLandedEvent {
    float impactSpeed;
};

struct PlayerJumpedEvent {};
struct PlayerSprintStartedEvent {};
struct PlayerSprintStoppedEvent {};
struct PlayerCrouchedEvent {};
struct PlayerStoodUpEvent {};

class EventBus {
public:
    template <typename Event, typename... Args>
    void publish(Args&&... args) {
        dispatcher_.trigger(Event{ std::forward<Args>(args)... });
    }

    template <typename Event>
    void enqueue(const Event& event) {
        dispatcher_.enqueue(event);
    }

    void update() {
        dispatcher_.update();
    }

    template <typename Event, auto Func, typename Instance>
    void subscribe(Instance* instance) {
        dispatcher_.sink<Event>().template connect<Func>(*instance);
    }

    template <typename Event, auto Func>
    void subscribe() {
        dispatcher_.sink<Event>().template connect<Func>();
    }

    template <typename Event, auto Func, typename Instance>
    void unsubscribe(Instance* instance) {
        dispatcher_.sink<Event>().template disconnect<Func>(*instance);
    }

    entt::dispatcher& raw() { return dispatcher_; }

private:
    entt::dispatcher dispatcher_;
};

} // namespace hitmarker
