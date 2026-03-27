#include "pch.h"

#include "ShellMenuConfig.h"

namespace
{
    constexpr const wchar_t* RegKeyCommands =
        L"SOFTWARE\\GitExtensions\\ModernShellEx\\Commands";
    constexpr const wchar_t* RegValueEnabled = L"Enabled";
    constexpr const wchar_t* RegValueShowAtRoot = L"ShowAtRoot";

    DWORD ReadDword(
        const HKEY hKey,
        const wchar_t* valueName,
        const DWORD defaultValue)
    {
        DWORD value = defaultValue;
        DWORD size = sizeof(DWORD);
        if (RegGetValueW(hKey, nullptr, valueName, RRF_RT_REG_DWORD,
            nullptr, &value, &size) != ERROR_SUCCESS)
            return defaultValue;

        return value;
    }

    CommandConfig ReadCommandConfig(
        const wchar_t* verb)
    {
        std::wstring keyPath = RegKeyCommands;
        keyPath += L'\\';
        keyPath += verb;

        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, keyPath.c_str(),
            0, KEY_READ, &hKey) != ERROR_SUCCESS)
            return { true, CommandVisibility::SubMenu };

        const DWORD enabled = ReadDword(hKey, RegValueEnabled, 1);
        const DWORD showAtRoot = ReadDword(hKey, RegValueShowAtRoot, 0);

        RegCloseKey(hKey);

        return {
            enabled != 0,
            showAtRoot != 0 ? CommandVisibility::Root : CommandVisibility::SubMenu,
        };
    }
}

// static
ShellMenuConfig ShellMenuConfig::Load()
{
    ShellMenuConfig config;
    for (const auto& definition : GetCommandDefinitions())
        config.m_entries[definition.Id] = ReadCommandConfig(definition.Verb);

    return config;
}

bool ShellMenuConfig::IsEnabled(
    const GitExCommand command) const
{
    const auto it = m_entries.find(command);
    return it == m_entries.cend() || it->second.Enabled;
}

CommandVisibility ShellMenuConfig::GetVisibility(
    const GitExCommand command) const
{
    const auto it = m_entries.find(command);
    return it == m_entries.cend()
        ? CommandVisibility::SubMenu
        : it->second.Visibility;
}
