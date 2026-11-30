using UnityEngine;

public class MainScene : MonoBehaviour
{
    private void Awake()
    {
        InitManager();

        gameObject.AddComponent<MainPlayerController>();
    }

    private void InitManager()
    {
        UIManager.Instance.Initialize();
        CharManager.Instance.Initialize();
        MissionManager.Instance.Initialize();
    }
}// end class
