namespace Editor
{
	/// <summary>
	/// Adds an entry to the Create menu of the asset browser. The class also needs the <see cref="AssetCreatorAttribute"/>.
	/// </summary>
	public abstract class AssetCreator
	{
		/// <summary>
		/// Writes the new asset to <paramref name="path"/>, which does not exist yet.
		/// The asset browser registers the file afterwards, an exception or a missing file counts as failed.
		/// </summary>
		public abstract void Create(string path);

		internal void Impl_Create(string path)
		{
			Create(path);
		}
	}
}
