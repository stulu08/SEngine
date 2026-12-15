-- Premake omits the platform of C# projects in .slnx files, so MSBuild falls back to AnyCPU,
-- which the generated .csproj does not define.
require('vstudio')

local sln2026 = premake.vstudio.sln2026

local function csharpPlatform(prj)
	if premake.project.iscsharp(prj) then
		local cfg = premake.project.getfirstconfig(prj)
		premake.w('<Platform Project="%s" />', premake.vstudio.dotnetbase.arch(cfg))
	end
end

premake.override(sln2026.elements, "project", function(base, prj)
	return table.join(base(prj), { csharpPlatform })
end)
