#pragma once

#include <string>

class GifRecorder
{
public:
    GifRecorder();
    ~GifRecorder();

    bool Start(const std::string& file_path, int width, int height);
    void Stop();
    bool IsRecording() const;

    // Capture the current screen and append it to the GIF.
    // Call once per frame while recording.
    void Update();

private:
    struct State;
    State* m_state = nullptr;
};
