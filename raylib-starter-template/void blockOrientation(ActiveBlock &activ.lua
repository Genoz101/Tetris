void blockOrientation(ActiveBlock &activeBlock){
   // Wipe the 4x4 grid clean before setting the new orientation
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 4; j++) {
            activeBlock.cell[i][j] = 0;
        }
    }

    //box block
    if(activeBlock.block == box_block){
            activeBlock.cell[0][0] = 1;
            activeBlock.cell[1][0] = 1;
            activeBlock.cell[0][1] = 1;
            activeBlock.cell[1][1] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*2;      
    }

    //bar block
    if(activeBlock.block == Block::bar_block){
    if(activeBlock.orientation == Orientation::up || 
       activeBlock.orientation == Orientation::right){
        activeBlock.cell[1][0] = 1;
        activeBlock.cell[1][1] = 1;
        activeBlock.cell[1][2] = 1;
        activeBlock.cell[1][3] = 1;
        activeBlock.totalW = CELL_WIDTH;
        activeBlock.totalH = CELL_HEIGHT * 4;
    }
    else if(activeBlock.orientation == Orientation::down || 
            activeBlock.orientation == Orientation::left){
        activeBlock.cell[0][1] = 1;
        activeBlock.cell[1][1] = 1;
        activeBlock.cell[2][1] = 1;
        activeBlock.cell[3][1] = 1;
        activeBlock.totalW = CELL_WIDTH * 4;
        activeBlock.totalH = CELL_HEIGHT;
    }
}

    //t block
    if(activeBlock.block == Block::t_block){
        if(activeBlock.orientation == Orientation::up){
            activeBlock.cell[0][0] = 1;
            activeBlock.cell[1][0] = 1;
            activeBlock.cell[2][0] = 1;
            activeBlock.cell[1][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::down){
            activeBlock.cell[1][0] = 1;
            activeBlock.cell[0][1] = 1;
            activeBlock.cell[1][1] = 1;
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::right) {
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[0][2] = 1;
            activeBlock.totalW = CELL_WIDTH * 2;
            activeBlock.totalH = CELL_HEIGHT * 3;
        }
        else if(activeBlock.orientation == Orientation::left) {
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[1][2] = 1;
            activeBlock.totalW = CELL_WIDTH * 2;
            activeBlock.totalH = CELL_HEIGHT * 3;
        }
    }
    
    //right L orientation
    if(activeBlock.block == Block::right_l){
        if(activeBlock.orientation == Orientation::up){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[0][2] = 1; 
            activeBlock.cell[1][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        if(activeBlock.orientation == Orientation::down){
            activeBlock.cell[2][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        if(activeBlock.orientation == Orientation::right){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[1][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        if(activeBlock.orientation == Orientation::left){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[2][0] = 1; 
            activeBlock.cell[0][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
    }

    //left L Orientation
    if(activeBlock.block == Block::left_l){
        if(activeBlock.orientation == Orientation::up){
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[1][2] = 1; 
            activeBlock.cell[0][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        else if(activeBlock.orientation == Orientation::down){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[2][0] = 1; 
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::right){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[0][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        else if(activeBlock.orientation == Orientation::left){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
    }

    //Z block
    if(activeBlock.block == Block::z_block){
        if(activeBlock.orientation == Orientation::up){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::down){
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[0][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        else if(activeBlock.orientation == Orientation::right){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[2][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::left){
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[0][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
    }

    //S block
    if(activeBlock.block == Block::s_block){
        if(activeBlock.orientation == Orientation::up){
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[2][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::down){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[1][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
        else if(activeBlock.orientation == Orientation::right){
            activeBlock.cell[1][0] = 1; 
            activeBlock.cell[2][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1;
            activeBlock.totalW = CELL_WIDTH*3;
            activeBlock.totalH = CELL_HEIGHT*2;
        }
        else if(activeBlock.orientation == Orientation::left){
            activeBlock.cell[0][0] = 1; 
            activeBlock.cell[0][1] = 1; 
            activeBlock.cell[1][1] = 1; 
            activeBlock.cell[1][2] = 1;
            activeBlock.totalW = CELL_WIDTH*2;
            activeBlock.totalH = CELL_HEIGHT*3;
        }
    }
}