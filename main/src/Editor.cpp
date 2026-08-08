#include "Editor.hpp"

#include "AtlasExporter.h"
#include "FpgImport.h"
#include "FpgLoader.h"
#include "panels/SpriteListPanel.hpp"
#include "panels/SpritePreviewPanel.hpp"
#include "panels/SpritePropertiesPanel.hpp"

#include "imgui.h"
#include "raylib.h"

#include <fstream>

namespace
{
    // Small text file next to the executable remembering the last
    // directory any file dialog was opened/saved in, so relaunching the
    // editor doesn't dump you back at the working directory every time.
    std::filesystem::path LastDirectoryConfigPath()
    {
        return std::filesystem::path(GetApplicationDirectory()) / "fpgeditor_lastdir.txt";
    }
}

std::string Editor::LoadLastDirectory()
{
    std::ifstream f(LastDirectoryConfigPath());
    std::string dir;
    if (f)
    {
        std::getline(f, dir);
    }
    if (dir.empty() || !std::filesystem::exists(dir))
    {
        dir = std::filesystem::current_path().string();
    }
    return dir;
}

void Editor::SaveLastDirectory(const std::string& dir)
{
    std::ofstream f(LastDirectoryConfigPath(), std::ios::trunc);
    if (f)
    {
        f << dir;
    }
}

void Editor::RememberDirectory(const std::string& path)
{
    std::filesystem::path p(path);
    std::filesystem::path dir = std::filesystem::is_directory(p) ? p : p.parent_path();
    if (dir.empty())
    {
        return;
    }
    m_last_directory = dir.string();
    SaveLastDirectory(m_last_directory);
}

Editor::Editor()
{
    m_panels.push_back(std::make_unique<SpriteListPanel>(this));
    m_panels.push_back(std::make_unique<SpritePreviewPanel>(this));
    m_panels.push_back(std::make_unique<SpritePropertiesPanel>(this));
    m_last_directory = LoadLastDirectory();
}

bool Editor::OpenFpg(const std::string& path)
{
    auto loaded = FpgLoader::Load(path);
    if (!loaded)
    {
        m_last_error = FpgLoader::GetLastError();
        return false;
    }
    m_document = std::move(*loaded);
    m_selected_code = m_document.sprites.empty() ? -1 : m_document.sprites.front().code;
    RebuildPreviews();
    return true;
}

bool Editor::SaveFpg()
{
    if (m_document.path.empty())
    {
        m_last_error = "No file path set - use Save As";
        return false;
    }
    return SaveFpgAs(m_document.path);
}

bool Editor::SaveFpgAs(const std::string& path)
{
    if (!FpgLoader::Save(m_document, path))
    {
        m_last_error = FpgLoader::GetLastError();
        return false;
    }
    m_document.path = path;
    m_document.IsDirty = false;
    return true;
}

bool Editor::ExportAtlas(const std::string& output_dir, const std::string& base_name, int32_t max_width, int32_t max_height)
{
    if (!AtlasExporter::ExportToDirectory(m_document, output_dir, base_name, max_width, max_height))
    {
        m_last_error = "Atlas export failed (see console)";
        return false;
    }
    return true;
}

void Editor::RebuildPreviews()
{
    FpgPreview::UnloadPreviews(m_previews);
    m_previews = FpgPreview::BuildPreviews(m_document);
}

const Texture2D* Editor::FindPreviewTexture(int32_t code) const
{
    for (const FpgPreview::SpritePreview& preview : m_previews)
    {
        if (preview.code == code)
        {
            return &preview.texture;
        }
    }
    return nullptr;
}

FpgSprite* Editor::SelectedSprite()
{
    return m_selected_code < 0 ? nullptr : m_document.FindByCode(m_selected_code);
}

void Editor::OnMenuBar()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Open FPG..."))
            {
                m_pending_action = PendingFileAction::Open;
                m_file_dialog.Open(ImGuiFileDialog::Mode::OpenFile, std::filesystem::current_path());
            }
            if (ImGui::MenuItem("Save", nullptr, false, !m_document.path.empty()))
            {
                SaveFpg();
            }
            if (ImGui::MenuItem("Save As..."))
            {
                m_pending_action = PendingFileAction::SaveAs;
                m_file_dialog.Open(ImGuiFileDialog::Mode::SaveFile, std::filesystem::current_path());
            }
            if (ImGui::MenuItem("Export Atlas..."))
            {
                ExportAtlas(".", "atlas", 2048, 2048);
            }
            ImGui::EndMenu();
        }
        if (!m_last_error.empty())
        {
            ImGui::SameLine(ImGui::GetWindowWidth() - 400.0f);
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", m_last_error.c_str());
        }
        ImGui::EndMainMenuBar();
    }
}

void Editor::OnFileDialog()
{
    if (m_pending_action == PendingFileAction::None)
    {
        return;
    }

    const std::filesystem::path dir = std::filesystem::current_path();
    m_file_dialog.Render(dir, dir, dir);
    if (m_file_dialog.HasResult())
    {
        ImGuiFileDialog::Result result = m_file_dialog.ConsumeResult();
        if (result.accepted)
        {
            if (m_pending_action == PendingFileAction::Open)
            {
                OpenFpg(result.path.string());
            }
            else if (m_pending_action == PendingFileAction::SaveAs)
            {
                SaveFpgAs(result.path.string());
            }
        }
        m_pending_action = PendingFileAction::None;
    }
}

void Editor::OnImGui()
{
    OnMenuBar();
    OnFileDialog();

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    const float menu_bar_height = ImGui::GetFrameHeight();
    const float top = viewport->Pos.y + menu_bar_height;
    const float height = viewport->Size.y - menu_bar_height;
    const float total_width = viewport->Size.x;

    const float left_width = total_width * 0.22f;
    const float right_width = total_width * 0.26f;
    const float center_width = total_width - left_width - right_width;

    struct Layout { float x, w; };
    const Layout columns[3] = {
        {viewport->Pos.x, left_width},
        {viewport->Pos.x + left_width, center_width},
        {viewport->Pos.x + left_width + center_width, right_width},
    };

    for (size_t i = 0; i < m_panels.size() && i < 3; ++i)
    {
        ImGui::SetNextWindowPos(ImVec2(columns[i].x, top), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(columns[i].w, height), ImGuiCond_Always);
        m_panels[i]->OnImGui();
    }
}
