using System.IO;
using System.Text;
using Stulu;

namespace Editor
{
	[AssetCreator("C# Script", ".cs")]
	internal class ScriptCreator : AssetCreator
	{
		public override void Create(string path)
		{
			string className = ToClassName(Path.GetFileNameWithoutExtension(path));
			File.WriteAllText(path,
				"using Stulu;\n\n" +
				"public class " + className + " : Component {\n" +
				"\tpublic override void onStart() {\n\t}\n\n" +
				"\tpublic override void onUpdate() {\n\t}\n" +
				"}\n");
			Log.Info("Scripts are compiled when the editor starts");
		}

		private static string ToClassName(string name)
		{
			StringBuilder className = new StringBuilder(name.Length + 1);
			foreach (char c in name)
				className.Append(c < 128 && char.IsLetterOrDigit(c) ? c : '_');
			if (className.Length == 0 || char.IsDigit(className[0]))
				className.Insert(0, '_');
			return className.ToString();
		}
	}
}
