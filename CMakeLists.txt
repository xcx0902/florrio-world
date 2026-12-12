cmake_minimum_required(VERSION 3.20)
project(florrio_world LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

include(cmake/Dependencies.cmake)
include(cmake/BuildIdentity.cmake)
include(cmake/ProtocolCheck.cmake)

add_custom_target(
  world_protocol_check
  COMMAND "${CMAKE_COMMAND}" -DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}
          -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ProtocolCheck.cmake"
  COMMENT "Checking shared protocol specifications and generated binding"
)

find_package(Threads REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(OpenSSL 3.0 REQUIRED COMPONENTS Crypto)

# world_core: deterministic simulation primitives. It must never include a wire
# header, a Boost networking header or a browser/UI object (the world_layering
# test enforces the include rule against server/core and server/sim).
add_library(
  world_core STATIC
  server/core/clock.cpp
  server/core/hash.cpp
  server/core/json.cpp
  server/core/rng.cpp
  server/core/spatial.cpp
  server/sim/authority.cpp
  server/sim/entity_store.cpp
  server/sim/replay.cpp
  server/sim/state_digest.cpp
  server/sim/player_session.cpp
  server/world/instances.cpp
  server/world/garden_map.cpp
  server/world/world_instance.cpp
  server/world/world_catalog.cpp
  server/world/behavior_types.cpp
  server/world/combat.cpp
  server/world/mob_ai.cpp
  server/world/petal_abilities.cpp
  server/world/spatial_constraints.cpp
)
target_include_directories(world_core PUBLIC server)
add_dependencies(world_core world_protocol_check)
target_compile_features(world_core PUBLIC cxx_std_20)
if(MSVC)
  target_compile_options(world_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(world_core PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# world_app: package identity, catalog loading and session/protocol application
# logic. This is where the wire layer becomes visible.
add_library(
  world_server STATIC
  server/auth/passkey.cpp
  server/app/session.cpp
  server/app/social.cpp
  server/app/performance.cpp
  server/app/runtime_info.cpp
  server/app/world_router.cpp
  server/app/termite_mounds.cpp
  server/app/startup.cpp
  server/catalog/package.cpp
  server/store/guests.cpp
  server/store/password.cpp
  server/net/account_routes.cpp
  server/net/admin_routes.cpp
  server/net/bug_routes.cpp
  "${WORLD_BUILD_INFO_SOURCE}"
)
add_dependencies(world_server world_build_identity)
target_link_libraries(
  world_server
  PUBLIC world_core SQLite::SQLite3 Threads::Threads OpenSSL::Crypto
)
if(MSVC)
  target_compile_options(world_server PRIVATE /W4 /permissive-)
else()
  target_compile_options(world_server PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
endif()

# world_host: production host. It links the disabled development-route unit, so
# no /world/test/* handler exists in the binary at all.
add_executable(world_host server/net/host.cpp server/net/dev_routes_disabled.cpp)
target_link_libraries(world_host PRIVATE world_server world_boost_headers)

# world_host_dev: the same host plus the development routes. This is the only
# binary that may step, disconnect or force a projection.
add_executable(
  world_host_dev server/net/host.cpp server/net/dev_routes_enabled.cpp
)
target_compile_definitions(world_host_dev PRIVATE WORLD_DEVELOPMENT=1)
target_link_libraries(world_host_dev PRIVATE world_server world_boost_headers)

option(WORLD_BUILD_BENCHMARKS "Build the native world performance benchmark" OFF)
if(WORLD_BUILD_BENCHMARKS)
  add_executable(world_benchmark tools/performance/world_benchmark.cpp)
  target_link_libraries(world_benchmark PRIVATE world_server)
  target_compile_definitions(
    world_benchmark PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_executable(world_ability_benchmark tools/performance/ability_benchmark.cpp)
  target_link_libraries(world_ability_benchmark PRIVATE world_core)
  target_compile_definitions(
    world_ability_benchmark PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(world_core_test tests/native/core_test.cpp)
  target_link_libraries(world_core_test PRIVATE world_core)
  target_compile_definitions(
    world_core_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_core COMMAND world_core_test)

  add_executable(world_simulation_test tests/native/simulation_test.cpp)
  target_link_libraries(world_simulation_test PRIVATE world_core)
  target_compile_definitions(
    world_simulation_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_simulation COMMAND world_simulation_test)

  add_executable(world_catalog_test tests/native/catalog_test.cpp)
  target_link_libraries(world_catalog_test PRIVATE world_server)
  target_compile_definitions(
    world_catalog_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_catalog COMMAND world_catalog_test)

  add_executable(world_runtime_info_test tests/native/runtime_info_test.cpp)
  target_link_libraries(world_runtime_info_test PRIVATE world_server)
  add_test(NAME world_runtime_info COMMAND world_runtime_info_test)

  add_executable(world_performance_test tests/native/performance_test.cpp)
  target_link_libraries(world_performance_test PRIVATE world_server)
  add_test(NAME world_performance COMMAND world_performance_test)

  add_executable(world_wire_test tests/native/wire_test.cpp)
  target_link_libraries(world_wire_test PRIVATE world_core)
  target_compile_definitions(
    world_wire_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_wire COMMAND world_wire_test)

  add_executable(world_store_test tests/native/store_test.cpp)
  target_link_libraries(world_store_test PRIVATE world_server)
  add_test(NAME world_store COMMAND world_store_test)

  add_executable(world_account_test tests/native/account_test.cpp)
  target_link_libraries(world_account_test PRIVATE world_server)
  add_test(NAME world_account COMMAND world_account_test)

  add_executable(world_bonus_test tests/native/bonus_test.cpp)
  target_link_libraries(world_bonus_test PRIVATE world_server)
  target_compile_definitions(
    world_bonus_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_bonus COMMAND world_bonus_test)

  add_executable(world_social_store_test tests/native/social_store_test.cpp)
  target_link_libraries(world_social_store_test PRIVATE world_server)
  add_test(NAME world_social_store COMMAND world_social_store_test)

  add_executable(world_social_wire_test tests/native/social_wire_test.cpp)
  target_link_libraries(world_social_wire_test PRIVATE world_server)
  add_test(NAME world_social_wire COMMAND world_social_wire_test)

  add_executable(world_social_session_test tests/native/social_session_test.cpp)
  target_link_libraries(world_social_session_test PRIVATE world_server)
  target_compile_definitions(
    world_social_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_social_session COMMAND world_social_session_test)

  add_executable(world_social_rewards_test tests/native/social_rewards_test.cpp)
  target_link_libraries(world_social_rewards_test PRIVATE world_core)
  target_compile_definitions(
    world_social_rewards_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_social_rewards COMMAND world_social_rewards_test)
  set_tests_properties(world_social_rewards PROPERTIES TIMEOUT 60)

  add_executable(world_passkey_test tests/native/passkey_test.cpp)
  target_link_libraries(world_passkey_test PRIVATE world_server)
  add_test(NAME world_passkey COMMAND world_passkey_test)

  add_executable(world_session_test tests/native/session_test.cpp)
  target_link_libraries(world_session_test PRIVATE world_server)
  add_test(NAME world_session COMMAND world_session_test)

  add_executable(world_world_session_test tests/native/world_session_test.cpp)
  target_link_libraries(world_world_session_test PRIVATE world_server)
  target_compile_definitions(world_world_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_world_session COMMAND world_world_session_test)

  add_executable(world_world_test tests/native/world_test.cpp)
  target_link_libraries(world_world_test PRIVATE world_core)
  target_compile_definitions(
    world_world_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_world COMMAND world_world_test)

  add_executable(world_ecology_test tests/native/ecology_test.cpp)
  target_link_libraries(world_ecology_test PRIVATE world_core)
  target_compile_definitions(
    world_ecology_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_ecology COMMAND world_ecology_test)

  add_executable(world_combat_test tests/native/combat_test.cpp)
  target_link_libraries(world_combat_test PRIVATE world_core)
  target_compile_definitions(world_combat_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_combat COMMAND world_combat_test)

  add_executable(world_talents_test tests/native/talents_test.cpp)
  target_link_libraries(world_talents_test PRIVATE world_core)
  target_compile_definitions(world_talents_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_talents COMMAND world_talents_test)

  add_executable(world_behavior_test tests/native/behavior_test.cpp)
  target_link_libraries(world_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_behavior COMMAND world_behavior_test)

  add_executable(world_magic_mimic_test tests/native/magic_mimic_test.cpp)
  target_link_libraries(world_magic_mimic_test PRIVATE world_core)
  target_compile_definitions(
    world_magic_mimic_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_magic_mimic COMMAND world_magic_mimic_test)

  add_executable(world_petal_recording_test tests/native/petal_recording_test.cpp)
  target_link_libraries(world_petal_recording_test PRIVATE world_core)
  target_compile_definitions(
    world_petal_recording_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_petal_recording COMMAND world_petal_recording_test)

  add_executable(world_desert_physics_test tests/native/desert_physics_test.cpp)
  target_link_libraries(world_desert_physics_test PRIVATE world_core)
  target_compile_definitions(
    world_desert_physics_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_desert_physics COMMAND world_desert_physics_test)

  add_executable(world_attraction2_test tests/native/attraction2_test.cpp)
  target_link_libraries(world_attraction2_test PRIVATE world_core)
  target_compile_definitions(
    world_attraction2_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_attraction2 COMMAND world_attraction2_test)

  add_executable(world_recording_combat_test tests/native/recording_combat_test.cpp)
  target_link_libraries(world_recording_combat_test PRIVATE world_core)
  target_compile_definitions(
    world_recording_combat_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_recording_combat COMMAND world_recording_combat_test)

  add_executable(world_ocean_jungle_behavior_test tests/native/ocean_jungle_behavior_test.cpp)
  target_link_libraries(world_ocean_jungle_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_ocean_jungle_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_ocean_jungle_behavior COMMAND world_ocean_jungle_behavior_test)

  add_executable(world_termite_mound_test tests/native/termite_mound_test.cpp)
  target_link_libraries(world_termite_mound_test PRIVATE world_server)
  target_compile_definitions(
    world_termite_mound_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_termite_mound COMMAND world_termite_mound_test)

  add_executable(world_sewers_behavior_test tests/native/sewers_behavior_test.cpp)
  target_link_libraries(world_sewers_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_sewers_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_sewers_behavior COMMAND world_sewers_behavior_test)

  add_executable(world_factory_behavior_test tests/native/factory_behavior_test.cpp)
  target_link_libraries(world_factory_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_factory_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_factory_behavior COMMAND world_factory_behavior_test)

  foreach(world_case IN ITEMS continuity transfer route_session spatial_constraints parallel)
    add_executable(world_${world_case}_test tests/native/world_${world_case}_test.cpp)
    target_link_libraries(world_${world_case}_test PRIVATE world_server)
    target_compile_definitions(
      world_${world_case}_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
    )
    add_test(NAME world_${world_case} COMMAND world_${world_case}_test)
  endforeach()
  set_tests_properties(world_parallel PROPERTIES TIMEOUT 60)

  add_executable(world_layering_test tests/native/layering_test.cpp)
  target_link_libraries(world_layering_test PRIVATE world_core)
  target_compile_definitions(
    world_layering_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_layering COMMAND world_layering_test)

  add_test(
    NAME world_standalone_paths
    COMMAND
      "${CMAKE_COMMAND}" -DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR} -P
      "${CMAKE_CURRENT_SOURCE_DIR}/cmake/StandaloneCheck.cmake"
  )
endif()

# Standalone export: a source-only tree that must not reference the sibling
# checkouts. `cmake --build . --target world_standalone_check` fails when a
# forbidden path appears outside documentation.
add_custom_target(
  world_standalone_check
  COMMAND
    "${CMAKE_COMMAND}" -DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/StandaloneCheck.cmake"
  COMMENT "Checking that the build does not read sibling repositories"
)
