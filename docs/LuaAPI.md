# Global Variables

```lua
    G_Time -- Time in seconds since the program started
```
# Global Functions

```lua
    G_SetPosition(name, x, y, z)
    G_SetSize(name, x, y, z)
    G_SetScale(name, x, y, z)
    G_SetRotation(name, x, y, z)

    G_GetPropertyBool(name) -> bool

    G_CreateObject(objectType, name, optionsTable)

    --[[
        Options:

            - "video":
                - file -> string
                - x -> number
                - y -> number
                - z -> number
                - sizeX -> number
                - sizeY -> number
                - sizeZ -> number
                - scaleX -> number
                - scaleY -> number
                - scaleZ -> number
                - scale -> number 
    ]]

    G_ExecuteEvent(eventType, eventAction, target1, target2)
``` 

# Global Callback Functions

```lua
    function G_OnLoad()
    function G_OnResourcePreload()
    function G_OnLoadComplete()
    function G_OnUpdate(delta)
    function G_OnDraw()
    function G_OnSlideChanged(name)
    function G_OnSequenceEvent(event)
    function G_OnSlideShow()
    function G_OnSlideHide()
    function G_OnKeyPress(name)
```
