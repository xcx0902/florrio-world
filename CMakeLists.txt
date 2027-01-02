cmake_minimum_required(VERSION 3.20)
project(florrio_world LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(MSVC)
  add_compile_options(/utf-8)
endif()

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
  server/core/activity_log.cpp
  server/core/clock.cpp
  server/core/hash.cpp
  server/core/json.cpp
  server/core/rng.cpp
  server/core/spatial.cpp
  server/sim/authority.cpp
  server/sim/entity_store.cpp
  server/sim/player_session.cpp
  server/sim/replay.cpp
  server/sim/state_digest.cpp
  server/world/behavior_catalog.cpp
  server/world/behavior_types.cpp
  server/world/combat/contact_rules.cpp
  server/world/combat/contacts.cpp
  server/world/combat/deaths.cpp
  server/world/combat/health.cpp
  server/world/combat/hit_effects.cpp
  server/world/combat/mitigation.cpp
  server/world/combat/projectiles.cpp
  server/world/combat/stats.cpp
  server/world/drops.cpp
  server/world/entities.cpp
  server/world/fixtures.cpp
  server/world/garden_map.cpp
  server/world/instances.cpp
  server/world/interactions.cpp
  server/world/mobs/ai.cpp
  server/world/mobs/attacks.cpp
  server/world/mobs/missiles.cpp
  server/world/mobs/movement.cpp
  server/world/mobs/summons.cpp
  server/world/mobs/targeting.cpp
  server/world/petals/abilities.cpp
  server/world/petals/area_effects.cpp
  server/world/petals/launch.cpp
  server/world/petals/lifecycle.cpp
  server/world/petals/loadout.cpp
  server/world/petals/orbit.cpp
  server/world/petals/preparation.cpp
  server/world/pyramid.cpp
  server/world/pyramid_map.cpp
  server/world/players.cpp
  server/world/spatial_constraints.cpp
  server/world/spawning.cpp
  server/world/npcs.cpp
  server/world/termite_mound.cpp
  server/world/travel.cpp
  server/world/visibility.cpp
  server/world/world_catalog.cpp
  server/world/world_events.cpp
  server/world/world_instance.cpp
  server/world/world_snapshot.cpp
)
target_include_directories(world_core PUBLIC server)
add_dependencies(world_core world_protocol_check)
target_compile_features(world_core PUBLIC cxx_std_20)
if(MSVC)
  target_compile_options(world_core PRIVATE /W4 /permissive-)
else()
  target_compile_options(world_core PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

# world_server: package identity, catalog loading and session/protocol application
# logic. This is where the wire layer becomes visible.
add_library(
  world_server STATIC
  server/app/admin_commands.cpp
  server/app/announcements.cpp
  server/app/performance.cpp
  server/app/publish.cpp
  server/app/requests.cpp
  server/app/rewards.cpp
  server/app/rift.cpp
  server/app/runtime_info.cpp
  server/app/session.cpp
  server/app/session_diagnostics.cpp
  server/app/session_profile.cpp
  server/app/session_world.cpp
  server/app/social.cpp
  server/app/startup.cpp
  server/app/termite_mounds.cpp
  server/app/world_projection.cpp
  server/app/world_router.cpp
  server/auth/passkey.cpp
  server/auth/rift_reward.cpp
  server/catalog/package.cpp
  server/net/account_routes.cpp
  server/net/registration_guard.cpp
  server/net/admin_routes.cpp
  server/net/bug_routes.cpp
  server/net/suggestion_routes.cpp
  server/net/rift_routes.cpp
  server/store/administration.cpp
  server/store/economy.cpp
  server/store/guests.cpp
  server/store/password.cpp
  server/store/progress.cpp
  server/store/rift_rewards.cpp
  server/store/schema.cpp
  server/store/social.cpp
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
if(MSVC)
  target_compile_options(world_host PRIVATE /bigobj)
  target_compile_options(world_host_dev PRIVATE /bigobj)
endif()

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
  add_executable(world_callback_benchmark tools/performance/router_callback_benchmark.cpp)
  target_link_libraries(world_callback_benchmark PRIVATE world_server)
  target_compile_definitions(
    world_callback_benchmark PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_executable(world_transfer_benchmark tools/performance/transfer_confirmation_benchmark.cpp)
  target_link_libraries(world_transfer_benchmark PRIVATE world_server)
  target_compile_definitions(
    world_transfer_benchmark PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
endif()

include(CTest)
if(BUILD_TESTING)
  foreach(rift_test IN ITEMS memory rewards session)
    add_executable(world_rift_${rift_test}_test tests/native/rift_${rift_test}_test.cpp)
    target_link_libraries(world_rift_${rift_test}_test PRIVATE world_server)
    target_compile_definitions(world_rift_${rift_test}_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
    add_test(NAME world_rift_${rift_test} COMMAND world_rift_${rift_test}_test)
  endforeach()
  add_executable(world_rift_world_test tests/native/rift_world_test.cpp)
  target_link_libraries(world_rift_world_test PRIVATE world_core)
  target_compile_definitions(world_rift_world_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_rift_world COMMAND world_rift_world_test)
  add_executable(world_publish_pipeline_test tests/native/publish_pipeline_test.cpp)
  target_link_libraries(world_publish_pipeline_test PRIVATE world_server)
  target_compile_definitions(world_publish_pipeline_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_publish_pipeline COMMAND world_publish_pipeline_test)
  set_tests_properties(world_publish_pipeline PROPERTIES TIMEOUT 90)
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

  add_executable(world_mark_test tests/native/mark_test.cpp)
  target_link_libraries(world_mark_test PRIVATE world_core)
  target_compile_definitions(
    world_mark_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_mark COMMAND world_mark_test)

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

  add_executable(world_npc_wire_test tests/native/npc_wire_test.cpp)
  target_link_libraries(world_npc_wire_test PRIVATE world_core)
  add_test(NAME world_npc_wire COMMAND world_npc_wire_test)

  add_executable(world_plinko_wire_test tests/native/plinko_wire_test.cpp)
  target_link_libraries(world_plinko_wire_test PRIVATE world_core)
  add_test(NAME world_plinko_wire COMMAND world_plinko_wire_test)

  add_executable(world_plinko_store_test tests/native/plinko_store_test.cpp)
  target_link_libraries(world_plinko_store_test PRIVATE world_server)
  add_test(NAME world_plinko_store COMMAND world_plinko_store_test)

  add_executable(world_plinko_session_test tests/native/plinko_session_test.cpp)
  target_link_libraries(world_plinko_session_test PRIVATE world_server)
  target_compile_definitions(
    world_plinko_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_plinko_session COMMAND world_plinko_session_test)
  find_program(WORLD_NODE_EXECUTABLE node)
  if(WORLD_NODE_EXECUTABLE)
    add_test(
      NAME world_plinko_native_protocol
      COMMAND "${WORLD_NODE_EXECUTABLE}"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/client/plinko-protocol-probe.mjs"
              $<TARGET_FILE:world_plinko_wire_test>
    )
    add_test(
      NAME world_npc_native_protocol
      COMMAND "${WORLD_NODE_EXECUTABLE}"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/client/npc-protocol-probe.mjs"
              --writer-fixtures $<TARGET_FILE:world_npc_wire_test>
    )
  endif()

  add_executable(world_store_test tests/native/store_test.cpp)
  target_link_libraries(world_store_test PRIVATE world_server)
  add_test(NAME world_store COMMAND world_store_test)

  add_executable(world_crown_unique_test tests/native/crown_unique_test.cpp)
  target_link_libraries(world_crown_unique_test PRIVATE world_server)
  add_test(NAME world_crown_unique COMMAND world_crown_unique_test)

  add_executable(world_npc_store_test tests/native/npc_store_test.cpp)
  target_link_libraries(world_npc_store_test PRIVATE world_server)
  add_test(NAME world_npc_store COMMAND world_npc_store_test)

  add_executable(world_shop_test tests/native/shop_test.cpp)
  target_link_libraries(world_shop_test PRIVATE world_server)
  target_compile_definitions(
    world_shop_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_shop COMMAND world_shop_test)

  add_executable(world_shop_session_test tests/native/shop_session_test.cpp)
  target_link_libraries(world_shop_session_test PRIVATE world_server)
  target_compile_definitions(
    world_shop_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_shop_session COMMAND world_shop_session_test)

  add_executable(world_shop_wire_test tests/native/shop_wire_test.cpp)
  target_link_libraries(world_shop_wire_test PRIVATE world_core)
  add_test(NAME world_shop_wire COMMAND world_shop_wire_test)
  if(WORLD_NODE_EXECUTABLE)
    add_test(NAME world_shop_native_protocol
      COMMAND "${WORLD_NODE_EXECUTABLE}"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/client/shop-protocol-probe.mjs"
              --writer-fixtures $<TARGET_FILE:world_shop_wire_test>)
  endif()

  add_executable(world_npc_session_test tests/native/npc_session_test.cpp)
  target_link_libraries(world_npc_session_test PRIVATE world_server)
  target_compile_definitions(
    world_npc_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_npc_session COMMAND world_npc_session_test)

  add_executable(world_account_test tests/native/account_test.cpp)
  target_link_libraries(world_account_test PRIVATE world_server)
  target_compile_definitions(world_account_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_account COMMAND world_account_test)
  add_executable(world_account_fixture tests/native/account_fixture.cpp)
  target_link_libraries(world_account_fixture PRIVATE world_server)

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
  # The capacity fixture fills 819,200 entity slots; avoid memory contention
  # with other whole-world tests.
  set_tests_properties(world_social_rewards PROPERTIES RUN_SERIAL TRUE)
  set_tests_properties(world_social_rewards PROPERTIES TIMEOUT 180)

  add_executable(world_passkey_test tests/native/passkey_test.cpp)
  target_link_libraries(world_passkey_test PRIVATE world_server)
  target_compile_definitions(world_passkey_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_passkey COMMAND world_passkey_test)

  add_executable(world_session_test tests/native/session_test.cpp)
  target_link_libraries(world_session_test PRIVATE world_server)
  target_compile_definitions(world_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_session COMMAND world_session_test)

  add_executable(world_reliable_feedback_test tests/native/reliable_feedback_test.cpp)
  target_link_libraries(world_reliable_feedback_test PRIVATE world_server)
  target_compile_definitions(world_reliable_feedback_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_reliable_feedback COMMAND world_reliable_feedback_test)

  add_executable(world_world_session_test tests/native/world_session_test.cpp)
  target_link_libraries(world_world_session_test PRIVATE world_server)
  target_compile_definitions(world_world_session_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_world_session COMMAND world_world_session_test)
  add_test(NAME world_world_session_frozen COMMAND world_world_session_test --frozen)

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

  add_executable(world_interactions_test tests/native/interactions_test.cpp)
  target_link_libraries(world_interactions_test PRIVATE world_core)
  target_compile_definitions(
    world_interactions_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_interactions COMMAND world_interactions_test)

  add_executable(world_talents_test tests/native/talents_test.cpp)
  target_link_libraries(world_talents_test PRIVATE world_core)
  target_compile_definitions(world_talents_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_talents COMMAND world_talents_test)

  add_executable(world_gameplay_fixes_test tests/native/gameplay_fixes_test.cpp)
  target_link_libraries(world_gameplay_fixes_test PRIVATE world_core)
  target_compile_definitions(world_gameplay_fixes_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_gameplay_fixes COMMAND world_gameplay_fixes_test)

  add_executable(world_fixes_audit_stress_test tests/native/fixes_audit_stress_test.cpp)
  target_link_libraries(world_fixes_audit_stress_test PRIVATE world_server)
  target_compile_definitions(
    world_fixes_audit_stress_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_fixes_audit_stress COMMAND world_fixes_audit_stress_test)

  add_executable(world_behavior_test tests/native/behavior_test.cpp)
  target_link_libraries(world_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_behavior COMMAND world_behavior_test)

  add_executable(world_sacrifice_test tests/native/sacrifice_test.cpp)
  target_link_libraries(world_sacrifice_test PRIVATE world_core)
  target_compile_definitions(
    world_sacrifice_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_sacrifice COMMAND world_sacrifice_test)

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

  add_executable(world_coral_broccoli_test tests/native/coral_broccoli_test.cpp)
  target_link_libraries(world_coral_broccoli_test PRIVATE world_core)
  target_compile_definitions(
    world_coral_broccoli_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_coral_broccoli COMMAND world_coral_broccoli_test)

  add_executable(world_desert_deploy_test tests/native/desert_deploy_test.cpp)
  target_link_libraries(world_desert_deploy_test PRIVATE world_core)
  target_compile_definitions(
    world_desert_deploy_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_desert_deploy COMMAND world_desert_deploy_test)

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

  foreach(jungle_case IN ITEMS calibration petal shooter)
    add_executable(world_jungle_${jungle_case}_test tests/native/jungle_${jungle_case}_test.cpp)
    target_link_libraries(world_jungle_${jungle_case}_test PRIVATE world_core)
    target_compile_definitions(
      world_jungle_${jungle_case}_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
    )
    add_test(NAME world_jungle_${jungle_case} COMMAND world_jungle_${jungle_case}_test)
  endforeach()

  add_executable(world_super_shooter_test tests/native/super_shooter_test.cpp)
  target_link_libraries(world_super_shooter_test PRIVATE world_core)
  target_compile_definitions(
    world_super_shooter_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_super_shooter COMMAND world_super_shooter_test)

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

  add_executable(world_hel_behavior_test tests/native/hel_behavior_test.cpp)
  target_link_libraries(world_hel_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_hel_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_hel_behavior COMMAND world_hel_behavior_test)

  add_executable(world_hel_pvp_test tests/native/hel_pvp_test.cpp)
  target_link_libraries(world_hel_pvp_test PRIVATE world_core)
  target_compile_definitions(
    world_hel_pvp_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_hel_pvp COMMAND world_hel_pvp_test)

  add_executable(world_hel_scoreboard_test tests/native/hel_scoreboard_test.cpp)
  target_link_libraries(world_hel_scoreboard_test PRIVATE world_server)
  target_compile_definitions(world_hel_scoreboard_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME world_hel_scoreboard COMMAND world_hel_scoreboard_test)
  if(WORLD_NODE_EXECUTABLE)
    add_test(NAME world_hel_scoreboard_native_protocol
      COMMAND "${WORLD_NODE_EXECUTABLE}"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/client/hel-scoreboard-probe.mjs"
              $<TARGET_FILE:world_hel_scoreboard_test>)
    add_test(NAME world_rift_native_protocol
      COMMAND "${WORLD_NODE_EXECUTABLE}"
              "${CMAKE_CURRENT_SOURCE_DIR}/tools/client/rift-protocol-probe.mjs"
              $<TARGET_FILE:world_rift_world_test>)
  endif()

  add_executable(world_factory_behavior_test tests/native/factory_behavior_test.cpp)
  target_link_libraries(world_factory_behavior_test PRIVATE world_core)
  target_compile_definitions(
    world_factory_behavior_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_factory_behavior COMMAND world_factory_behavior_test)

  foreach(pyramid_case IN ITEMS map lifecycle behavior)
    add_executable(world_pyramid_${pyramid_case}_test tests/native/pyramid_${pyramid_case}_test.cpp)
    target_link_libraries(world_pyramid_${pyramid_case}_test PRIVATE world_server)
    target_compile_definitions(
      world_pyramid_${pyramid_case}_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
    )
    add_test(NAME world_pyramid_${pyramid_case} COMMAND world_pyramid_${pyramid_case}_test)
  endforeach()

  foreach(world_case IN ITEMS continuity transfer route_session hel_route spatial_constraints parallel)
    add_executable(world_${world_case}_test tests/native/world_${world_case}_test.cpp)
    target_link_libraries(world_${world_case}_test PRIVATE world_server)
    target_compile_definitions(
      world_${world_case}_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
    )
    add_test(NAME world_${world_case} COMMAND world_${world_case}_test)
  endforeach()
  add_test(NAME world_route_session_frozen COMMAND world_route_session_test --frozen)
  add_test(NAME world_npc_session_frozen COMMAND world_npc_session_test --frozen)
  set_tests_properties(world_parallel PROPERTIES TIMEOUT 180)

  add_executable(world_layering_test tests/native/layering_test.cpp)
  target_link_libraries(world_layering_test PRIVATE world_core)
  target_compile_definitions(
    world_layering_test PRIVATE WORLD_SOURCE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}"
  )
  add_test(NAME world_layering COMMAND world_layering_test)
endif()

# Standalone export: code and data must not depend on sibling checkouts or
# historical plans. The check fails when a forbidden path appears in source.
set(world_standalone_check_command
    "${CMAKE_COMMAND}" -DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/StandaloneCheck.cmake"
)
add_custom_target(
  world_standalone_check
  COMMAND ${world_standalone_check_command}
  COMMENT "Checking that the build is independent of sibling repositories and historical plans"
  VERBATIM
)
if(BUILD_TESTING)
  add_test(NAME world_standalone_paths COMMAND ${world_standalone_check_command})
endif()
