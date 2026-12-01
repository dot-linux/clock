// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "application.h"

#include "base/dbus.h"

namespace clockapp {

App::App() = default;

App::~App() = default;

void App::publish(dot::base::dbus::Connection* bus)
{
    if (!bus)
        return;
    m_object = std::make_unique<dot::base::dbus::Object>(bus, kPath, kService);
    m_object->addMethod(
        "open",
        [this](const std::vector<std::string>&, const std::string& activationToken) {
            activateRequested.emit(activationToken);
        },
        dot::base::dbus::ArgumentNames{{"paths", "activationToken"}, {}});
    // Only this process writes the alarms file, so the alarm service asks
    // here to start a finished timer again.
    m_object->addMethod(
        "RepeatTimer", [this](const std::string& id) { repeatTimerRequested.emit(id); },
        dot::base::dbus::ArgumentNames{{"id"}, {}});
    m_object->publish();
}

void App::publishInstance(dot::base::dbus::Connection* bus)
{
    if (!bus)
        return;
    // The dock's view of a running application: it stays in the dock with
    // its window closed, and the dock's Quit (and Command+Q) ends it here
    // rather than closing its window.
    m_instance = std::make_unique<dot::base::dbus::Object>(bus, "/org/dot/Application",
                                                                "org.dot.Application");
    m_instance->addProperty("AppId", [] { return std::string("dot-clock"); });
    m_instance->addProperty("ShowsInDock", [] { return true; });
    m_instance->addMethod(
        "Launch",
        [this](const std::vector<std::string>&, const std::string& activationToken) {
            activateRequested.emit(activationToken);
        },
        dot::base::dbus::ArgumentNames{{"paths", "activationToken"}, {}});
    m_instance->addMethod("Quit", [this] { quitRequested.emit(); });
    m_instance->publish();
    bus->requestName("org.dot.Application.dot_clock");
}

} // namespace clockapp
