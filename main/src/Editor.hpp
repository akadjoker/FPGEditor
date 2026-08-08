#pragma once

#include "EditorPanel.hpp"
#include "FpgPreview.h"
#include "FpgTypes.h"
#include "ImGuiFileDialog.h"

#include <memory>
#include <string>
#include <vector>

// Owns the currently open FpgDocument + its GPU previews + the current
// selection, and lays out the fixed 3-column UI (sprite list / preview /
// properties) each frame. Panels reach all of this through the pointer
// EditorPanel is constructed with - they don't own any FPG state
// themselves.
class Editor
{
public:
    Editor();

    void OnImGui();

    // File actions - also used by the panels' own buttons/menu entries.
    bool OpenFpg(const std::string& path);
    bool SaveFpg();               // overwrites m_document.path
    bool SaveFpgAs(const std::string& path);
    bool ImportImage(const std::string& path);
    bool ExportAtlas(const std::string& output_dir, const std::string& base_name, int32_t max_width, int32_t max_height);

    // Opens the file dialog for one of the above actions, starting in
    // whatever directory was last used (persisted across runs - see
    // LoadLastDirectory/SaveLastDirectory in Editor.cpp).
    void RequestOpenFpg();
    void RequestSaveFpgAs();
    void RequestImportImage();

    FpgDocument& Document() { return m_document; }
    const FpgDocument& Document() const { return m_document; }

    // Rebuilds every preview texture from m_document. Call after any
    // structural change (add/remove sprite, repaint pixels, reload) -
    // there's no incremental update, see FpgPreview.h's own note.
    void RebuildPreviews();
    const std::vector<FpgPreview::SpritePreview>& Previews() const { return m_previews; }
    const Texture2D* FindPreviewTexture(int32_t code) const;

    int32_t SelectedCode() const { return m_selected_code; }
    void SelectSprite(int32_t code) { m_selected_code = code; }
    FpgSprite* SelectedSprite();

    const std::string& LastError() const { return m_last_error; }

private:
    FpgDocument m_document;
    std::vector<FpgPreview::SpritePreview> m_previews;
    int32_t m_selected_code = -1;
    std::string m_last_error;

    std::vector<std::unique_ptr<EditorPanel>> m_panels;

    ImGuiFileDialog m_file_dialog;
    enum class PendingFileAction { None, Open, SaveAs, ImportImage };
    PendingFileAction m_pending_action = PendingFileAction::None;
    std::string m_last_directory;

    void OnMenuBar();
    void OnFileDialog();
    void OpenFileDialog(PendingFileAction action, ImGuiFileDialog::Mode mode, const std::string& initial_name = {});
    void RememberDirectory(const std::string& path);

    static std::string LoadLastDirectory();
    static void SaveLastDirectory(const std::string& dir);
};
