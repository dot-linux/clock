add_library(clock-service STATIC alarmservice.cpp)
target_link_libraries(clock-service PUBLIC clock-alarm-logic)

add_executable(dot-clock-alarms main.cpp)
target_link_libraries(dot-clock-alarms PRIVATE clock-service)
install(TARGETS dot-clock-alarms RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# The translated copy, which the top level's dot_add_translations makes.
install(FILES ${CMAKE_BINARY_DIR}/dot-clock-alarms.desktop DESTINATION ${CMAKE_INSTALL_FULL_SYSCONFDIR}/xdg/autostart)
configure_file(org.dot.ClockAlarms.service.in ${CMAKE_CURRENT_BINARY_DIR}/org.dot.ClockAlarms.service @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.dot.ClockAlarms.service
        DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/services)
