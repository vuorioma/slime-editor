# Downloads single files from a tagged GitHub repository into the build tree, without cloning it
# or fetching its (large) release archives.
# github_files(<owner/repo> <tag> <out var> <path>...) downloads each path not there yet into
# <build>/_sdk/<repo>-<tag>/<path> and sets <out var> to that directory.
function(github_files repo tag out_var)
    string(REPLACE "/" "_" name "${repo}")
    set(dir "${CMAKE_BINARY_DIR}/_sdk/${name}-${tag}")
    foreach(path ${ARGN})
        if(EXISTS "${dir}/${path}")
            continue()
        endif()
        message(STATUS "Downloading ${repo} ${tag}: ${path}")
        file(DOWNLOAD "https://raw.githubusercontent.com/${repo}/${tag}/${path}" "${dir}/${path}.part"
             STATUS status TLS_VERIFY ON)
        list(GET status 0 code)
        if(NOT code EQUAL 0)
            list(GET status 1 message)
            message(FATAL_ERROR "Failed to download ${path} from ${repo} ${tag}: ${message}")
        endif()
        file(RENAME "${dir}/${path}.part" "${dir}/${path}")
    endforeach()
    set(${out_var} "${dir}" PARENT_SCOPE)
endfunction()
