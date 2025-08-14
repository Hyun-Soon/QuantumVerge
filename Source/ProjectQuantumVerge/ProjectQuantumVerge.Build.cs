// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;


public class ProjectQuantumVerge : ModuleRules
{
	public ProjectQuantumVerge(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		//하위 폴더 자동탐색 함수입니다
        void AddIncludePathsRecursively(string RootPath)
        {
            foreach (string dir in System.IO.Directory.GetDirectories(RootPath, "*", System.IO.SearchOption.AllDirectories))
            {
                PublicIncludePaths.Add(dir);
            }
            PublicIncludePaths.Add(RootPath); // 루트도 포함
        }

        // 1) 모듈 루트 전체 포함 (이걸로 GAS/XXX/YYY.h 형태 지원)
        PublicIncludePaths.Add(ModuleDirectory);

        // 2) 그리고 하위 주요 폴더들을 재귀적으로 포함
        AddIncludePathsRecursively(Path.Combine(ModuleDirectory, "Character"));
        AddIncludePathsRecursively(Path.Combine(ModuleDirectory, "Core"));
        AddIncludePathsRecursively(Path.Combine(ModuleDirectory, "GAS"));
        AddIncludePathsRecursively(Path.Combine(ModuleDirectory, "UI"));
        //AddIncludePathsRecursively(Path.Combine(ModuleDirectory, "System"));			//System 모듈 만들기 시작하면 주석해제

        //     PublicIncludePaths.AddRange(new string[] {
        //Path.Combine(ModuleDirectory, "Character"),
        //         Path.Combine(ModuleDirectory, "Core"),
        //         Path.Combine(ModuleDirectory, "GAS")         
        //     });
    
		PublicIncludePaths.AddRange(new string[] {
            Path.Combine(ModuleDirectory, "Public"),
            Path.Combine(ModuleDirectory, "Public/Animation")
            });

        PublicDependencyModuleNames.Remove("HTTP");
        PublicDependencyModuleNames.Remove("Curl");
        PublicDependencyModuleNames.Remove("CurlHttp");

        PublicDependencyModuleNames.AddRange(new string[] {
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",

			// UI 필요모듈
			// Author : 현승학
			// Date : 2025-07-09
			"UMG",

			// GAS 필요 모듈
			// Author : 현승학
			// Date : 2025-07-09
			"GameplayTags",
            "GameplayTasks",
            "GameplayAbilities",

			//AIController 사용하려면
			"AIModule",

			//나이아가라 모듈
			"Niagara",

			// 제너릭 어플리케이션 -> 화면 변동 감지할 델리게이트 하려고 포함
			"ApplicationCore",

			// Slate 모듈
			// Author : 임현순
			// Date : 2025-07-31
			"Slate",
			"SlateCore",
        });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
