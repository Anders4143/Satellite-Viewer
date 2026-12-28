# Applies a git patch to the current directory, once.
#
# Used as a FetchContent PATCH_COMMAND, which runs in the fetched source folder:
#   cmake -DGIT_EXECUTABLE=<git> -DPATCH_FILE=<file.patch> -P apply_patch.cmake
#
# CMake can rerun the patch step on a checkout that is already patched, for
# example after the build folder's step stamps are reset. A plain `git apply`
# would fail then, so this first checks whether the patch is already in place.

if(NOT GIT_EXECUTABLE OR NOT PATCH_FILE)
    message(FATAL_ERROR "apply_patch.cmake needs -DGIT_EXECUTABLE and -DPATCH_FILE")
endif()

get_filename_component(patch_name "${PATCH_FILE}" NAME)

# If the patch can be reversed cleanly, it has already been applied.
execute_process(
    COMMAND "${GIT_EXECUTABLE}" apply --reverse --check "${PATCH_FILE}"
    RESULT_VARIABLE already_applied
    OUTPUT_QUIET ERROR_QUIET)
if(already_applied EQUAL 0)
    message(STATUS "${patch_name}: already applied")
    return()
endif()

execute_process(
    COMMAND "${GIT_EXECUTABLE}" apply "${PATCH_FILE}"
    RESULT_VARIABLE apply_result
    ERROR_VARIABLE apply_error)
if(NOT apply_result EQUAL 0)
    message(FATAL_ERROR
        "${patch_name} could not be applied:\n${apply_error}\n"
        "If the fetched source was edited by hand, delete build/<preset>/_deps/sgp4-* and configure again.")
endif()
message(STATUS "${patch_name}: applied")
