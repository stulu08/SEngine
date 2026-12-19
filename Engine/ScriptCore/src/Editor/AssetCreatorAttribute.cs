using System;

namespace Editor
{
	/// <summary>
	/// Names the entry of an <see cref="AssetCreator"/> in the Create menu of the asset browser
	/// </summary>
	[AttributeUsage(AttributeTargets.Class, AllowMultiple = false, Inherited = false)]
	public class AssetCreatorAttribute : Attribute
	{
		/// <param name="name">Shown in the menu, the default file name is "New " followed by it</param>
		/// <param name="extension">Extension of the created file including the dot, for example ".json"</param>
		public AssetCreatorAttribute(string name, string extension)
		{
			this.name = name;
			this.extension = extension;
		}
		/// <summary>
		/// Shown in the menu, the default file name is "New " followed by it
		/// </summary>
		public string name;
		/// <summary>
		/// Extension of the created file including the dot
		/// </summary>
		public string extension;
	}
}
