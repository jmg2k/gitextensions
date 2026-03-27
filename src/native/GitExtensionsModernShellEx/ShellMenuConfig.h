#pragma once

#include "pch.h"
#include "CommandInfo.h"

/// <summary>
///  Determines where a configured context menu command is displayed.
/// </summary>
enum class CommandVisibility : DWORD
{
    /// <summary>The command appears as a sub-item under the "Git Extensions" root entry (default).</summary>
    SubMenu = 0,

    /// <summary>The command appears directly at the context menu root instead of as a sub-item.</summary>
    Root = 1,
};

/// <summary>
///  Per-command configuration as read from the registry.
/// </summary>
struct CommandConfig
{
    bool Enabled;
    CommandVisibility Visibility;
};

/// <summary>
///  Reads the shell context menu configuration from the registry.
/// </summary>
/// <remarks>
///  Settings are stored under:
///    HKEY_CURRENT_USER\SOFTWARE\GitExtensions\ModernShellEx\Commands\&lt;verb&gt;
///
///  Per-command registry values:
///    Enabled     REG_DWORD  1 = shown (default), 0 = hidden
///    ShowAtRoot  REG_DWORD  0 = sub-menu (default), 1 = root level
///
///  If a command key or value is absent the default values above apply.
/// </remarks>
class ShellMenuConfig
{
public:
    /// <summary>Loads the configuration from the registry. Missing keys or values use defaults.</summary>
    static ShellMenuConfig Load();

    /// <summary>Returns <see langword="true"/> if the command should be displayed at all.</summary>
    bool IsEnabled(GitExCommand command) const;

    /// <summary>Returns where the command should appear in the context menu.</summary>
    CommandVisibility GetVisibility(GitExCommand command) const;

private:
    std::map<GitExCommand, CommandConfig> m_entries;
};
