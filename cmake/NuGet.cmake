# Downloads and extracts a NuGet package once per build tree.
# nuget_fetch(<package id> <version> <out var>) sets <out var> to the extracted directory.
function(nuget_fetch package version out_var)
    set(root "${CMAKE_BINARY_DIR}/_nuget")
    set(dir "${root}/${package}.${version}")

    if(NOT EXISTS "${dir}/.complete")
        set(archive "${root}/${package}.${version}.zip")
        message(STATUS "Downloading NuGet package ${package} ${version}")
        file(DOWNLOAD "https://www.nuget.org/api/v2/package/${package}/${version}" "${archive}"
             STATUS status TLS_VERIFY ON)
        list(GET status 0 code)
        if(NOT code EQUAL 0)
            list(GET status 1 message)
            message(FATAL_ERROR "Failed to download ${package} ${version}: ${message}")
        endif()
        file(REMOVE_RECURSE "${dir}")
        file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${dir}" TOUCH)
        file(REMOVE "${archive}")
        file(TOUCH "${dir}/.complete")
    endif()

    set(${out_var} "${dir}" PARENT_SCOPE)
endfunction()
