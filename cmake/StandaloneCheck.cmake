# Build inputs and code must not refer to sibling checkouts or the historical
# implementation-plan directory.
if(NOT DEFINED SOURCE_ROOT)
  message(FATAL_ERROR "StandaloneCheck requires -DSOURCE_ROOT")
endif()

# Provenance comments may name a source repository; only path-like references
# would make the build depend on a checkout.
string(CONCAT sibling_parent "../" "florrio-")
string(CONCAT wave_repo "florrio-" "wave/")
string(CONCAT legacy_repo "florrio-" "legacy/")
string(CONCAT plan_dir "go" "als")
set(forbidden "${sibling_parent}" "${wave_repo}" "${legacy_repo}"
    "${plan_dir}/" "${plan_dir}\\" "\"${plan_dir}\"" "'${plan_dir}'")
set(scan_directories server cmake data tools tests web protocol .github)
set(scan_files CMakeLists.txt package.json)

set(violations "")
foreach(directory IN LISTS scan_directories)
  if(NOT IS_DIRECTORY "${SOURCE_ROOT}/${directory}")
    continue()
  endif()
  file(
    GLOB_RECURSE files
    RELATIVE "${SOURCE_ROOT}"
    "${SOURCE_ROOT}/${directory}/*"
  )
  list(FILTER files EXCLUDE REGEX "^${directory}/local/")
  foreach(relative IN LISTS files)
    if(IS_DIRECTORY "${SOURCE_ROOT}/${relative}")
      continue()
    endif()
    if(relative STREQUAL "cmake/StandaloneCheck.cmake")
      continue()
    endif()
    file(READ "${SOURCE_ROOT}/${relative}" content LIMIT 1048576)
    foreach(token IN LISTS forbidden)
      string(FIND "${content}" "${token}" position)
      if(NOT position EQUAL -1)
        list(APPEND violations "${relative}: ${token}")
      endif()
    endforeach()
  endforeach()
endforeach()

foreach(relative IN LISTS scan_files)
  if(NOT EXISTS "${SOURCE_ROOT}/${relative}")
    continue()
  endif()
  file(READ "${SOURCE_ROOT}/${relative}" content)
  foreach(token IN LISTS forbidden)
    string(FIND "${content}" "${token}" position)
    if(NOT position EQUAL -1)
      list(APPEND violations "${relative}: ${token}")
    endif()
  endforeach()
endforeach()

if(violations)
  string(REPLACE ";" "\n  " rendered "${violations}")
  message(FATAL_ERROR "Non-standalone source references found:\n  ${rendered}")
endif()
message(STATUS "Standalone check passed: no sibling repository or historical plan references")
