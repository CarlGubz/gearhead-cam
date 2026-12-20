// SPDX-License-Identifier: MIT
#pragma once

// A project's storage as New Project and Project Settings offer it
// (mitcad#2628): one choice of three, Local (versions on this computer),
// Git (versions also in a git repository that others share; the kind is
// ProjectState::Kind::Cloud in code and "cloud" in the core's JSON and the
// logs, kept so for old settings and tests) and Gearhead CAM Cloud (shown only
// while Gearhead CAM Cloud is on). What changing it does: Local -> Git shares the
// project (Project Settings' Share), Git -> Local stops syncing, Local or
// Git -> Gearhead CAM Cloud moves the project there (what Move Project to Gearhead CAM
// Cloud... did, with the same card and checks); a Gearhead CAM Cloud project's
// storage is not changed here.

#include <optional>

#include <QString>
#include <QVector>

#include "Projects.hpp"

namespace mitcad {

enum class ProjectStorage { Local, Git, MitCadCloud };

// The storage of a project of `kind`; none for no project and for a folder
// without versions.
std::optional<ProjectStorage> projectStorageOf(ProjectState::Kind kind);

// The storage's name as the user reads it: "Local", "Git", "Gearhead CAM Cloud".
QString projectStorageName(ProjectStorage storage);
// The project's kind as every place names it (mitcad#2634: File › Project's
// title "Project: Garden (Gearhead CAM Cloud)", the project indicator, the
// Projects panel, Project Settings' Storage): its storage's name, "No
// versions" for a folder without versions, "" for none. `remotes`: a Local
// repository with remotes it follows none of
// (ProjectState::unfollowedRemotes), named Git as Project Settings shows
// it until a remote is chosen there.
QString projectKindName(ProjectState::Kind kind, bool remotes = false);
// The storage in the logs: "local", "cloud" (Git, as the core names it) or
// "mitcad cloud".
QString projectStorageLogWord(ProjectStorage storage);

// The choices the Storage control offers, in their order: Local, Git, and
// Gearhead CAM Cloud while it is on.
QVector<ProjectStorage> projectStorageChoices(bool mitcadCloudOn);
// The choices for the log: "Local | Git | Gearhead CAM Cloud".
QString projectStorageChoicesText(bool mitcadCloudOn);

// What choosing `to` for a project stored in `from` does.
enum class StorageChange {
  None,              // the same storage
  Share,             // Local -> Git: the address, then Share
  StopSyncing,       // Git -> Local: the remote removed, asked first
  MoveToMitCadCloud, // Local or Git -> Gearhead CAM Cloud: the move card
  NotOffered,        // from Gearhead CAM Cloud: not changed here
};
StorageChange projectStorageChange(ProjectStorage from, ProjectStorage to);
// Whether the choice `to` is enabled for a project stored in `from`.
bool projectStorageChoiceEnabled(ProjectStorage from, ProjectStorage to);

} // namespace mitcad
