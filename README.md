<a id="readme-top"></a>
<br/>
<div align="center">
<h3 align="center">Dev Watermark Plugin</h3>

<p align="center">
	Unreal Engine plugin that adds watermark and either WIP text or build name into PIE and development builds.
	
*Note that the plugin was developed for UE5.6 and might not work on other versions requiring tweaks*
</p>
</div>

## About

![Screenshot 2026-12-12 004010.png](Images/Screenshot%202026-12-12%20004010.png)
The plugin will work out of the box after enabling but to display **Build Name** or switch to **Steam NDA Watermark** you need to make some changes to your game project **(C++ only)**.

You can change the watermark settings under `Project Settings -> Plugins -> DevWatermark`

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### 1. Changing build name

By default, the C++ version of the watermark widget is used, but you can switch it to `W_DevWatermark` if you want build name to be displayed.
![Screenshot 2026-12-11 221111.png](Images/Screenshot%202026-12-11%20221111.png)
![Screenshot 2026-12-11 221302.png](Images/Screenshot%202026-12-11%20221302.png)

To change the build name you should add DevWatermark plugin as private dependency and do the following in your game module's startup method:

```csharp
public class MyGame : ModuleRules
{
	public MyGame(ReadOnlyTargetRules Target) : base(Target)
	{
		// (...)
		
		PrivateDependencyModuleNames.Add("DevWatermark");
	}
}
```

```c++
void FMyGameModule::StartupModule()
{
	if (FDevWatermarkModule* WatermarkModule = FModuleManager::Get().LoadModulePtr<FDevWatermarkModule>(TEXT("DevWatermark")))
	{
		WatermarkModule->SetBuildName( BUILD_NAME );
	}
}
```

The `BUILD_NAME` macro could be pre-defined in the `YourGame.Build.cs` file or be passed as argument if you are using CI (but this is not implemented right now).

For example, you could use date for build names:

```csharp
using System; // for DateTime

public class MyGame : ModuleRules
{
	public MyGame(ReadOnlyTargetRules Target) : base(Target)
	{
		// (...)
		
		string Date = DateTime.UtcNow.Date.ToString("yyyy_MM_dd");
		PublicDefinitions.Add($"BUILD_NAME=TEXT(\"development_build_{Date}\")");
	}
}
```

![Screenshot 2026-12-11 235638.png](Images/Screenshot%202026-12-11%20235638.png)

Though you can also use version naming, commit hashes or anything else.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### 2. Steam NDA Watermark

![Screenshot 2026-12-12 002301.png](Images/Screenshot%202026-12-12%20002301.png)

The default watermark only shows current user and PC name, but you can switch to using **Steam NDA Watermark**. It shows the `SteamID` and current time making it easy to track leaks
if you are making a closed beta-test in steam for example. Though this requires some changes to the game project and it's why it's not available out of the box. Here are the changes you need to make:

1. Change `bUsingSteam` to true in `DevWatermark.Build.cs`

```csharp
public class DevWatermark : ModuleRules
{
	private bool bUsingSteam = true; // <- change this to true
	
	public DevWatermark(ReadOnlyTargetRules Target) : base(Target)
	{
		// ...
	}
}
```

2. Modify `DefaultEngine.ini` to use `OnlineSubsystemSteam`

```ini
[OnlineSubsystem]
DefaultPlatformService=Steam

[OnlineSubsystemSteam]
bEnabled=true
SteamDevAppId=480
bInitServerOnClient=true

[/Script/Engine.GameEngine]
+NetDriverDefinitions=(DefName="GameNetDriver",DriverClassName="OnlineSubsystemSteam.SteamNetDriver",DriverClassNameFallback="OnlineSubsystemUtils.IpNetDriver")

[/Script/OnlineSubsystemSteam.SteamNetDriver]
NetConnectionClassName="OnlineSubsystemSteam.SteamNetConnection"
```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### 3. Showing WIP text instead of build name

By default, plugin shows build name in packaged builds and hides it in PIE sessions tho this can be changed by setting this property:
![Screenshot 2026-12-11 235933.png](Images/Screenshot%202026-12-11%20235933.png)

`Show Work in Progress` and `Show Work in Progress In Editor` display the text like this:
![Screenshot 2026-12-12 000135.png](Images/Screenshot%202026-12-12%20000135.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Contributing
We welcome contributions! If you want to help improve the project, feel free to fork the repository and submit pull requests. Here's how you can get involved:

1. Fork the repo.
```
git clone https://github.com/fnaxi/DevWatermark.git DevWatermark
```

2. Create a new branch
```
git checkout -b feature-name
```

3. Make your changes and commit them
```
git commit -m 'Add feature'
```

4. Push to the branch
```
git push origin feature-name
```

5. Submit a pull request.

`NOTE:` See the contributing guidelines for more details.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### Top Contributors

<a href="https://github.com/fnaxi/DeadAir/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=fnaxi/DeadAir" alt="contrib.rocks image" />
</a>

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!---
## Q&A
-->
<!---
### `Q:` *Question?*
Answer
-->
<!---
<p align="right">(<a href="#readme-top">back to top</a>)</p>
-->

