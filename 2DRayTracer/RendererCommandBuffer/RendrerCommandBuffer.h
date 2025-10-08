//
//  RendrerCommandBuffer.h
//  2DRayTracer
//
//  Created by Pari Patankar on 08/10/25.
//

#pragme once
#include "RendererCommand.h"
#include <vector>
#include <memory>

class RendererCommandBuffer{
public:
    template<typename T, typename... Args> //template functoin to create and add any type of draw command
    void push(Args&&... args){
        //creates new commands of type T in a list
        m_commands.push_back(std::make_unique<T>(std::forward<Args>(args)...));
    }
    //clear the entire list of commands
    void clear(){
        m_commands.clear();
    }
    //main rendrer will only read these commnads
    const std::vector<std::unique_ptr<IRendererCommand>>& getCommands() const{
        return m_commands;
    }
private:
    std::vector<std::unique_ptr<IRendererCommand>> m_commands;
};
