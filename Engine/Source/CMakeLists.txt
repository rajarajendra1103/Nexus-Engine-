set(PLATFORM_SOURCES Core/Platform/PlatformFactory.cpp)

if(WIN32)
    list(APPEND PLATFORM_SOURCES
        Core/Platform/WindowsPlatform.h
        Core/Platform/WindowsPlatform.cpp
    )
elseif(UNIX AND NOT APPLE)
    list(APPEND PLATFORM_SOURCES
        Core/Platform/LinuxPlatform.h
        Core/Platform/LinuxPlatform.cpp
    )
endif()

add_library(NexusCore STATIC
    Core/Platform/Platform.h
    ${PLATFORM_SOURCES}
)

target_include_directories(NexusCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_definitions(NexusCore PRIVATE
    $<$<BOOL:${WIN32}>:NOMINMAX WIN32_LEAN_AND_MEAN>
)
