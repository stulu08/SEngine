-- Returns a build command that copies only changed files. Unlike {COPYDIR} it can filter by name
-- and fails the build when a source is missing.
-- options.mirror removes files that no longer exist in the source.
-- options.exclude_folders are names, robocopy only compares paths when they are absolute.
function sync_folder(from, to, files, options)
	options = options or {}

	local command = string.format('robocopy %%[%s] %%[%s]', from, to)
	for _, pattern in ipairs(files or {}) do
		command = command .. ' "' .. pattern .. '"'
	end
	if options.recursive ~= false then
		command = command .. " /S"
	end
	if options.mirror then
		command = command .. " /PURGE"
	end
	for _, folder in ipairs(options.exclude_folders or {}) do
		command = command .. ' /XD "' .. folder .. '"'
	end
	for _, pattern in ipairs(options.exclude_files or {}) do
		command = command .. ' /XF "' .. pattern .. '"'
	end

	-- robocopy reports success with exit codes below 8
	return command .. " /R:2 /W:1 /NJH /NJS /NDL /NFL /NP & if errorlevel 8 (exit /b 1) else (ver >nul)"
end
