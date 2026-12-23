#pragma once

namespace Engine {
    // What an open editor in the window saves back on OK; the API refuses to change it meanwhile.
    enum class EditTarget {
        Settings,
        Routes,
        Group,
        Profile,
    };

    // Only the main thread opens and closes editors.
    class EditLock {
    public:
        // id -1 covers every id of the target.
        explicit EditLock(EditTarget target, int id = -1);
        ~EditLock();

        EditLock(const EditLock &) = delete;
        EditLock &operator=(const EditLock &) = delete;

    private:
        EditTarget target_;
        int id_;
    };

    // Also queried by the subscription worker before removing a failed profile.
    bool IsBeingEdited(EditTarget target, int id = -1);

    bool AnyEditorOpen();
} // namespace Engine
