#include <stdio.h>

using namespace std;

int main() {
    int shadowAttack=9, bandageCount=10;
    int currentHealth=30, maxHealth=35, currentArmor=20;
    int i;
    
    printf("炉石传说枯萎之影与绷带交互模拟器\n\n");
    
    // 模拟使用绷带的过程
    printf("初始数据：\n枯萎之影攻击力%d  生命值(%d/%d)  护甲(%d)  绷带数量(%d)\n", shadowAttack, currentHealth, maxHealth, currentArmor, bandageCount);
        for(i = 1; i <= bandageCount; i++) {
            printf("\n使用第%d张绷带:\n", i);
            
            int armorDamage=0, healthDamage=0;
            bool needCure = true;
            if(currentHealth >= maxHealth) {
                // 满血情况：先治疗(无效)，然后攻击
                printf("对手满血，治疗无效\n");
                
                needCure = false;
            }
            
            // 攻击处理(优先消耗护甲)
            if(currentArmor > 0) {
                if (currentArmor >= shadowAttack){
                    armorDamage = shadowAttack;
                    currentArmor -= armorDamage;
                }else{
                    armorDamage = currentArmor;
                    healthDamage=shadowAttack-currentArmor;
                    
                    currentArmor = 0;
                    currentHealth -= healthDamage;
                }
            } else {
                healthDamage = shadowAttack;
                currentHealth -= shadowAttack;
            }
            
            // 检查是否死亡
            if(currentHealth <= 0) {
                printf("对手已死亡，绷带无法复活\n");
                printf("\n结果: 在第%d张绷带时击杀对手\n", i);
                printf("最后一击时对手剩余生命值: %d\n", currentHealth);
                break;
            }
            
            // 治疗处理
            if (needCure){
                int tempHealth = currentHealth;
                currentHealth += 3;
                if(currentHealth > maxHealth) {
                    currentHealth = maxHealth;
                }
                printf("进行治疗, %d/%d -> %d/%d\n", tempHealth, maxHealth, currentHealth, maxHealth);
            }
            
            printf("枯萎之影攻击，消耗%d护甲，造成%d伤害(剩余%d/%d生命值, %d护甲)\n",
                       armorDamage, healthDamage, currentHealth, maxHealth, currentArmor);
            
        }
        
        // 输出最终结果
        if(i > bandageCount) {
            printf("\n结果: 使用所有%d张绷带后\n", bandageCount);
            printf("对手剩余状态: %d/%d生命值, %d护甲\n", currentHealth, maxHealth, currentArmor);
        } else if(currentHealth > 0) {
            printf("\n结果: 使用%d张绷带后\n", i);
            printf("对手剩余状态: %d/%d生命值, %d护甲\n", currentHealth, maxHealth, currentArmor);
        }
    
    printf("模拟结束\n");
    return 0;
}
