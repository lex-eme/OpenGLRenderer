set(SOURCES
        imconfig.h
        imgui.cpp
        imgui.h
        imgui_demo.cpp
        imgui_draw.cpp
        imgui_impl_glfw.cpp
        imgui_impl_glfw.h
        imgui_internal.h
        imgui_tables.cpp
        imgui_widgets.cpp
        imstb_rectpack.h
        imstb_textedit.h
        imstb_truetype.h
        imgui_impl_opengl3.cpp
        imgui_impl_opengl3.h
        imgui_impl_opengl3_loader.h
        imgui_stdlib.h
        imgui_stdlib.cpp
        GraphEditor.cpp
        GraphEditor.h
        ImCurveEdit.cpp
        ImCurveEdit.h
        ImGradient.cpp
        ImGradient.h
        ImGuizmo.cpp
        ImGuizmo.h
        ImLightRig.h
        ImSequencer.cpp
        ImSequencer.h
        ImVectorEditor.cpp
        ImVectorEditor.h
        ImZoomSlider.h
)

add_library(imgui-glfw STATIC)
target_sources(imgui-glfw PRIVATE ${SOURCES})
target_link_libraries(imgui-glfw PUBLIC glfw)
set(imgui_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")