package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class IncreaseCommand extends Command
	{private String variable;
     private float value;
     public IncreaseCommand(String v, float val)
     	{variable = v;
         value = val;}
     public void execute(TreeMap<String, Variable> variables) throws InterpreterException
     	{if(!variables.containsKey(variable))
            {throw new InterpreterException("Variable Not Found");}
         Variable obj = variables.get(variable);
         if(obj.datatype.equals("int"))
            {obj.value = (int)((Integer)obj.value + value);}
         else if(obj.datatype.equals("float"))
            {obj.value = (Float)obj.value + value;}
         else
            {throw new InterpreterException("Increase Works Only On Numbers");}
        System.out.println(variable + " Increased");}}