#include "GifRecorder.h"

// raylib's own static lib already bundles a compiled msf_gif.h (used
// internally by rcore.c for ExportImageToMemory-style GIF support), so
// defining MSF_GIF_IMPL again here collides with those symbols at link
// time. Just need the declarations - the implementation comes from
// libraylib.a.
#include "msf_gif.h"

#include "raylib.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

struct GifRecorder::State
{
    MsfGifState gif_state = {};
    std::string file_path;
    int width = 0;
    int height = 0;
    bool recording = false;
    std::vector<uint8_t> pixel_buffer;
};

static int RoundToPowerOfTwo(int value)
{
    int result = 1;
    while (result < value)
    {
        result <<= 1;
    }
    return result;
}

GifRecorder::GifRecorder()
    : m_state(new State())
{
}

GifRecorder::~GifRecorder()
{
    Stop();
    delete m_state;
}

bool GifRecorder::Start(const std::string& file_path, int width, int height)
{
    if (m_state->recording)
    {
        Stop();
    }

    if (width <= 0 || height <= 0)
    {
        return false;
    }

    // GIF dimensions must be powers of two for some encoders; msf_gif handles
    // arbitrary sizes but powers of two keep file sizes predictable.
    m_state->width = RoundToPowerOfTwo(width);
    m_state->height = RoundToPowerOfTwo(height);
    m_state->width = std::max(1, m_state->width);
    m_state->height = std::max(1, m_state->height);
    m_state->file_path = file_path;

    msf_gif_begin(&m_state->gif_state, m_state->width, m_state->height);
    m_state->recording = true;
    return true;
}

void GifRecorder::Stop()
{
    if (!m_state->recording)
    {
        return;
    }

    MsfGifResult result = msf_gif_end(&m_state->gif_state);
    if (result.data && result.dataSize > 0)
    {
        SaveFileData(m_state->file_path.c_str(), static_cast<uint8_t*>(result.data), result.dataSize);
        msf_gif_free(result);
    }

    m_state->recording = false;
    m_state->file_path.clear();
    m_state->width = 0;
    m_state->height = 0;
}

bool GifRecorder::IsRecording() const
{
    return m_state->recording;
}

void GifRecorder::Update()
{
    if (!m_state->recording)
    {
        return;
    }

    // raylib's screen capture returns RGBA pixels.
    Image screen = LoadImageFromScreen();
    if (screen.data == nullptr)
    {
        return;
    }

    // Resize / crop to the recording dimensions expected by msf_gif.
    const size_t pixel_count = static_cast<size_t>(m_state->width) * m_state->height;
    m_state->pixel_buffer.resize(pixel_count * 4);

    const int src_w = screen.width;
    const int src_h = screen.height;
    const uint8_t* src = static_cast<const uint8_t*>(screen.data);

    for (int y = 0; y < m_state->height; ++y)
    {
        for (int x = 0; x < m_state->width; ++x)
        {
            const size_t dst_index = static_cast<size_t>(y * m_state->width + x) * 4;
            if (x < src_w && y < src_h)
            {
                const size_t src_index = static_cast<size_t>(y * src_w + x) * 4;
                m_state->pixel_buffer[dst_index + 0] = src[src_index + 0];
                m_state->pixel_buffer[dst_index + 1] = src[src_index + 1];
                m_state->pixel_buffer[dst_index + 2] = src[src_index + 2];
                m_state->pixel_buffer[dst_index + 3] = src[src_index + 3];
            }
            else
            {
                m_state->pixel_buffer[dst_index + 0] = 0;
                m_state->pixel_buffer[dst_index + 1] = 0;
                m_state->pixel_buffer[dst_index + 2] = 0;
                m_state->pixel_buffer[dst_index + 3] = 255;
            }
        }
    }

    UnloadImage(screen);

    msf_gif_frame(&m_state->gif_state,
                  m_state->pixel_buffer.data(),
                  0,  // centiSeconds per frame (0 = let encoder decide)
                  m_state->width * 4,
                  16); // bit depth
}
